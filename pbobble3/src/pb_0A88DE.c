/* ROM 0x0A88DE: scan CPU playfield columns for valid drop targets and spawn D1.w queued bubbles at 0x41F768. */
#include "pb_auto.h"

/* ROM 0x000F1E: advance PRNG state at A5-0x250A (state = state * 7 + 5) and swap words into D0. */
static int pb_000F1E_sub(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int32_t s = (int32_t)rd32(m, a5 - 0x250Au);     /* 0x000F1E move.l -$250a(a5), d0 */
    uint32_t d0 = (uint32_t)(s * 7 + 5);            /* 0x000F22..0x000F2A muls.l #$7, d0 ; addq.l #$5, d0 */

    wr32(m, a5 - 0x250Au, d0);                      /* 0x000F2C move.l d0, -$250a(a5) */
    r->d[0] = (d0 << 16) | (d0 >> 16);              /* 0x000F30 swap d0 */
    r->a[7] += 4u;                                  /* 0x000F32 rts */
    return 0;
}

/* Shared helper for the 6 character attack color tables (reads +0x97/+0x98(a0), marks +0x90+idx = 1). */
static uint32_t lookup_char_color(const f3mem_t *m, f3regs_t *r, uint32_t a0,
                                  uint32_t save_a_sp, uint32_t d1, uint32_t a1, uint32_t tbl)
{
    uint32_t t_sp = save_a_sp - 8u;
    uint32_t tptr;
    uint32_t d0;

    r->a[7] = t_sp;
    wr32(m, t_sp + 0u, d1);
    wr32(m, t_sp + 4u, a1);
    tptr = a0 + 0x90u;
    d0 = (uint32_t)rd8(m, a0 + 0x98u);
    wr8(m, tptr + d0, 1u);
    tptr = tbl + ((uint32_t)rd8(m, a0 + 0x97u) << 3);
    d0 = (uint32_t)rd8(m, tptr + d0);
    r->a[7] = save_a_sp;
    return d0;
}

int Pb_0A88DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_a_sp = sp - 12u;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3], d4 = r->d[4];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2], a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t save_d1_sp, save_col_sp;
    int seg_entry = 0;
    int rc;

    switch (r->pc) {
    case 0x000A8DA8u:
        /* Mid-routine injection for dead branch 0x0A8DA8 (unreachable because table 0x0A8DAC is all 0x10). */
        seg_entry = 1;
        save_a_sp = sp;
        goto L_0A8DA8;
    default:
        break;
    }

    r->a[7] = save_a_sp - 4u;
    wr32(m, save_a_sp + 0u, r->a[1]);               /* 0x0A88DE movem.l a1-a3, -(a7) */
    wr32(m, save_a_sp + 4u, r->a[2]);
    wr32(m, save_a_sp + 8u, r->a[3]);
    save_d1_sp = r->a[7];
    wr32(m, save_d1_sp, d1);                        /* 0x0A88E2 movem.l d1, -(a7) */

    a2 = 0x0041CDD0u;                               /* 0x0A88E6 */
    wr32(m, a2 + 0u, 0xFFFFFFFFu);                  /* 0x0A88EC */
    wr32(m, a2 + 4u, 0xFFFFFFFFu);                  /* 0x0A88F2 */
    wr32(m, a2 + 8u, 0xFFFFFFFFu);                  /* 0x0A88FA */
    wr32(m, a2 + 12u, 0xFFFFFFFFu);                 /* 0x0A8902 */

    a1 = a4;                                        /* 0x0A890A */
    d1 = set_word(d1, rd16(m, 0x0041F788u));        /* 0x0A890C */
    d1 = (d1 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d1 - rd8(m, 0x0041F828u)); /* 0x0A8912 */
    d1 = set_word(d1, (uint16_t)(d1 + 1u));         /* 0x0A8918 */
    d1 = set_word(d1, (uint16_t)(d1 << 4));         /* 0x0A891C */
    a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)d1; /* 0x0A891E */

    save_col_sp = save_d1_sp - 4u;
    r->a[7] = save_col_sp;
    wr32(m, save_col_sp, a1);                       /* 0x0A8920 movem.l a1, -(a7) */

    /* Scan 8 left/straight drop columns into 0x41CDD0[0..7] */
    d0 &= 0xFFFF0000u;                              /* 0x0A8924 clr.w d0 */
    do {
        uint32_t inner_sp = save_col_sp - 4u;
        r->a[7] = inner_sp;
        wr32(m, inner_sp, a1);                      /* 0x0A8926 movem.l a1, -(a7) */
        for (;;) {
            uint8_t f38 = rd8(m, 0x0041F838u);      /* 0x0A892A btst.b #$1, $41f838.l */
            uint8_t rbit = (uint8_t)(rd8(m, a1 + 5u) & 0x01u);
            int check_pair;

            if ((f38 & 0x02u) == 0u) {              /* 0x0A8932 bne.b $a893e */
                check_pair = (rbit != 0u);          /* 0x0A8934, 0x0A893A, 0x0A893C */
            } else {
                check_pair = (rbit == 0u);          /* 0x0A893E, 0x0A8944 */
            }
            if (!check_pair) {
                if (rd8(m, a1 + 2u) != 0u) {        /* 0x0A8946, 0x0A894C */
                    break;
                }
                wr8(m, a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0, rd8(m, a1 + 5u)); /* 0x0A894E, 0x0A8954 */
            } else {
                uint8_t t = rd8(m, a1 + 2u);        /* 0x0A8956 */
                if (t != 0u) {                      /* 0x0A895C */
                    if (t != 0xFFu) {               /* 0x0A895E, 0x0A8964 */
                        break;
                    }
                }
                a3 = a1 + 0x10u;                    /* 0x0A8966, 0x0A8968 */
                t = rd8(m, a3 + 2u);                /* 0x0A896E */
                if (t != 0u) {                      /* 0x0A8974 */
                    if (t != 0xFFu) {               /* 0x0A8976, 0x0A897C */
                        break;
                    }
                }
                wr8(m, a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0, 0xFFu); /* 0x0A897E */
            }
            d3 = (d3 & 0xFFFFFF00u) | rd8(m, a1 + 5u); /* 0x0A8984 */
            if ((uint8_t)d3 == 0u) {                /* 0x0A8988 */
                break;
            }
            d1 = (uint32_t)rd8(m, 0x0041F828u) << 4; /* 0x0A898A, 0x0A898E, 0x0A8990, 0x0A8992, 0x0A8998 */
            a1 -= (uint32_t)(int32_t)(int16_t)(uint16_t)d1; /* 0x0A899A, 0x0A899C */
        }
        a1 = rd32(m, inner_sp);                     /* 0x0A899E movem.l (a7)+, a1 */
        r->a[7] = save_col_sp;
        a1 += 0x10u;                                /* 0x0A89A2 */
        d0 = set_word(d0, (uint16_t)(d0 + 1u));     /* 0x0A89A8 */
    } while ((uint16_t)d0 < 8u);                    /* 0x0A89AC, 0x0A89B0 */

    a1 = rd32(m, save_col_sp);                      /* 0x0A89B4 movem.l (a7)+, a1 */
    r->a[7] = save_d1_sp;

    /* Scan 7 right/diagonal drop columns into 0x41CDD8[1..7] */
    d0 = set_word(d0, 1u);                          /* 0x0A89B8 */
    a1 += 0x10u;                                    /* 0x0A89BC */
    a2 += 8u;                                       /* 0x0A89C2 */
    do {
        uint32_t inner_sp = save_d1_sp - 4u;
        r->a[7] = inner_sp;
        wr32(m, inner_sp, a1);                      /* 0x0A89C8 movem.l a1, -(a7) */
        for (;;) {
            uint8_t f38 = rd8(m, 0x0041F838u);      /* 0x0A89CC btst.b #$1, $41f838.l */
            uint8_t rbit = (uint8_t)(rd8(m, a1 + 5u) & 0x01u);
            int check_pair;

            if ((f38 & 0x02u) == 0u) {              /* 0x0A89D4 bne.b $a89e0 */
                check_pair = (rbit == 0u);          /* 0x0A89D6, 0x0A89DC, 0x0A89DE */
            } else {
                check_pair = (rbit != 0u);          /* 0x0A89E0, 0x0A89E6 */
            }
            if (!check_pair) {
                if (rd8(m, a1 + 2u) != 0u) {        /* 0x0A89E8, 0x0A89EE */
                    break;
                }
                wr8(m, a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0, rd8(m, a1 + 5u)); /* 0x0A89F0, 0x0A89F6 */
            } else {
                uint8_t t = rd8(m, a1 + 2u);        /* 0x0A89F8 */
                if (t != 0u) {                      /* 0x0A89FE */
                    if (t != 0xFFu) {               /* 0x0A8A00, 0x0A8A06 */
                        break;
                    }
                }
                a3 = a1 - 0x10u;                    /* 0x0A8A08, 0x0A8A0A */
                t = rd8(m, a3 + 2u);                /* 0x0A8A10 */
                if (t != 0u) {                      /* 0x0A8A16 */
                    if (t != 0xFFu) {               /* 0x0A8A18, 0x0A8A1E */
                        break;
                    }
                }
                wr8(m, a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0, 0xFFu); /* 0x0A8A20 */
            }
            d3 = (d3 & 0xFFFFFF00u) | rd8(m, a1 + 5u); /* 0x0A8A26 */
            if ((uint8_t)d3 == 0u) {                /* 0x0A8A2A */
                break;
            }
            d1 = (uint32_t)rd8(m, 0x0041F828u) << 4; /* 0x0A8A2C, 0x0A8A30, 0x0A8A32, 0x0A8A34, 0x0A8A3A */
            a1 -= (uint32_t)(int32_t)(int16_t)(uint16_t)d1; /* 0x0A8A3C, 0x0A8A3E */
        }
        a1 = rd32(m, inner_sp);                     /* 0x0A8A40 movem.l (a7)+, a1 */
        r->a[7] = save_d1_sp;
        a1 += 0x10u;                                /* 0x0A8A44 */
        d0 = set_word(d0, (uint16_t)(d0 + 1u));     /* 0x0A8A4A */
    } while ((uint16_t)d0 < 8u);                    /* 0x0A8A4E, 0x0A8A52 */

    d1 = rd32(m, save_d1_sp);                       /* 0x0A8A56 movem.l (a7)+, d1 */
    a1 = rd32(m, save_a_sp + 0u);                   /* 0x0A8A5A movem.l (a7)+, a1-a3 */
    a2 = rd32(m, save_a_sp + 4u);
    a3 = rd32(m, save_a_sp + 8u);

    wr32(m, save_a_sp + 0u, a1);                    /* 0x0A8A5E movem.l a1-a3, -(a7) */
    wr32(m, save_a_sp + 4u, a2);
    wr32(m, save_a_sp + 8u, a3);
    r->a[7] = save_a_sp;

    d1 = set_word(d1, (uint16_t)(d1 - 1u));         /* 0x0A8A62 subi.w #$1, d1 */
    a2 = 0x0041CDD0u;                               /* 0x0A8A66 */
    wr32(m, a2 + 0x10u, rd32(m, a2 + 0u));          /* 0x0A8A6C */
    wr32(m, a2 + 0x14u, rd32(m, a2 + 4u));          /* 0x0A8A70 */
    wr32(m, a2 + 0x18u, rd32(m, a2 + 8u));          /* 0x0A8A76 */
    wr32(m, a2 + 0x1Cu, rd32(m, a2 + 12u));         /* 0x0A8A7C */

    for (;;) {
        uint8_t char_id;
        uint32_t pobj;

        a1 = rd32(m, 0x0041F768u);                  /* 0x0A8A82 */
        push_long(m, r, a1);                        /* 0x0A8A88 movem.l a1, -(a7) */
        if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {  /* 0x0A8A8C, 0x0A8A94 */
            pobj = 0x00413510u;                     /* 0x0A8A96, 0x0A8A9C */
        } else {
            pobj = 0x00413410u;                     /* 0x0A8A9E */
        }
        d2 = (d2 & 0xFFFFFF00u) | rd8(m, pobj + 0x3Fu); /* 0x0A8AA4 */
        a1 = rd32(m, r->a[7]);                      /* 0x0A8AA8 movem.l (a7)+, a1 */
        r->a[7] += 4u;

        char_id = (uint8_t)d2;
        if (char_id == 6u) {                        /* 0x0A8AAC, 0x0A8AB0 */
            goto use_bag_rng;
        } else if (char_id == 7u) {                 /* 0x0A8AB4, 0x0A8AB8 */
            goto use_bag_rng;
        } else if (char_id == 8u) {                 /* 0x0A8ABC, 0x0A8AC0 */
            goto use_bag_rng;
        } else if (char_id == 9u) {                 /* 0x0A8AC4, 0x0A8AC8 */
            goto use_bag_rng;
        } else if (char_id == 3u) {                 /* 0x0A8ACC, 0x0A8AD0 */
            goto use_bag_seq;
        } else if (char_id == 2u) {                 /* 0x0A8AD4, 0x0A8AD8 */
            goto use_bag_rng;
        } else {                                    /* 0x0A8ADC */
            goto use_rng_only;
        }

    use_bag_rng:
        {
            uint32_t rng_sp = save_a_sp - 12u;
            r->a[7] = rng_sp;
            wr32(m, rng_sp + 0u, d1);               /* 0x0A8AE0 movem.l d1/a1-a2, -(a7) */
            wr32(m, rng_sp + 4u, a1);
            wr32(m, rng_sp + 8u, a2);
            push_long(m, r, 0x000A8AEAu);           /* 0x0A8AE4 jsr $f1e.l */
            pb_000F1E_sub(m, r);
            d0 = r->d[0];
            d1 = rd32(m, rng_sp + 0u);              /* 0x0A8AEA */
            a1 = rd32(m, rng_sp + 4u);
            a2 = rd32(m, rng_sp + 8u);
            r->a[7] = save_a_sp;

            d0 = set_word(d0, (uint16_t)d0 & 0x000Fu); /* 0x0A8AEE */
            while ((uint16_t)d0 >= 7u) {            /* 0x0A8AF2, 0x0A8AF6 */
                d0 = set_word(d0, (uint16_t)(d0 - 7u)); /* 0x0A8AF8, 0x0A8AFC */
            }
            {
                uint32_t bag_sp = save_a_sp - 8u;
                uint32_t bag_ptr;
                r->a[7] = bag_sp;
                wr32(m, bag_sp + 0u, d1);           /* 0x0A8AFE movem.l d1/a1, -(a7) */
                wr32(m, bag_sp + 4u, a1);
                bag_ptr = a0 + 0x90u;               /* 0x0A8B02, 0x0A8B04 */
                d1 = set_word(d1, 6u);              /* 0x0A8B0A */
                d2 &= 0xFFFF0000u;                  /* 0x0A8B0E */
                for (;;) {
                    if (rd8(m, bag_ptr + (uint32_t)(int32_t)(int16_t)(uint16_t)d0) == 0u) { /* 0x0A8B10, 0x0A8B14 */
                        break;
                    }
                    d0 = set_word(d0, (uint16_t)(d0 + 1u)); /* 0x0A8B16 */
                    if ((uint16_t)d0 >= 7u) {       /* 0x0A8B1A, 0x0A8B1E */
                        d0 &= 0xFFFF0000u;          /* 0x0A8B20 */
                    }
                    d1 = set_word(d1, (uint16_t)(d1 - 1u)); /* 0x0A8B22 */
                    if ((uint16_t)d1 == 0xFFFFu) {
                        uint32_t clr_ptr = bag_ptr;
                        r->a[7] = bag_sp - 4u;
                        wr32(m, bag_sp - 4u, bag_ptr); /* 0x0A8B26 movem.l a1, -(a7) */
                        d1 = set_word(d1, 6u);      /* 0x0A8B2A */
                        do {
                            wr8(m, clr_ptr++, 0u);  /* 0x0A8B2E */
                            d1 = set_word(d1, (uint16_t)(d1 - 1u)); /* 0x0A8B30 */
                        } while ((uint16_t)d1 != 0xFFFFu);
                        r->a[7] = bag_sp;           /* 0x0A8B34 movem.l (a7)+, a1 */
                        wr8(m, a0 + 0x97u, (uint8_t)(rd8(m, a0 + 0x97u) + 1u)); /* 0x0A8B38 */
                        wr8(m, a0 + 0x97u, (uint8_t)(rd8(m, a0 + 0x97u) & 0x01u)); /* 0x0A8B3E */
                        d0 &= 0xFFFF0000u;          /* 0x0A8B44 */
                        break;
                    }
                }
                wr8(m, a0 + 0x98u, (uint8_t)d0);    /* 0x0A8B46 */
                d1 = rd32(m, bag_sp + 0u);          /* 0x0A8B4A movem.l (a7)+, d1/a1 */
                a1 = rd32(m, bag_sp + 4u);
                r->a[7] = save_a_sp;
                goto pick_col;                      /* 0x0A8B4E */
            }
        }

    use_bag_seq:
        {
            uint32_t bag_sp = save_a_sp - 12u;
            uint32_t bag_ptr;
            r->a[7] = bag_sp;
            wr32(m, bag_sp + 0u, d0);               /* 0x0A8B50 movem.l d0-d1/a1, -(a7) */
            wr32(m, bag_sp + 4u, d1);
            wr32(m, bag_sp + 8u, a1);
            bag_ptr = a0 + 0x90u;                   /* 0x0A8B54, 0x0A8B56 */
            d1 = set_word(d1, 6u);                  /* 0x0A8B5C */
            d0 &= 0xFFFF0000u;                      /* 0x0A8B60 */
            for (;;) {
                if (rd8(m, bag_ptr + (uint32_t)(int32_t)(int16_t)(uint16_t)d0) == 0u) { /* 0x0A8B62, 0x0A8B66 */
                    break;
                }
                d0 = set_word(d0, (uint16_t)(d0 + 1u)); /* 0x0A8B68 */
                d1 = set_word(d1, (uint16_t)(d1 - 1u)); /* 0x0A8B6C */
                if ((uint16_t)d1 == 0xFFFFu) {
                    uint32_t clr_ptr = bag_ptr;
                    r->a[7] = bag_sp - 4u;
                    wr32(m, bag_sp - 4u, bag_ptr);  /* 0x0A8B70 movem.l a1, -(a7) */
                    d1 = set_word(d1, 6u);          /* 0x0A8B74 */
                    do {
                        wr8(m, clr_ptr++, 0u);      /* 0x0A8B78 */
                        d1 = set_word(d1, (uint16_t)(d1 - 1u)); /* 0x0A8B7A */
                    } while ((uint16_t)d1 != 0xFFFFu);
                    r->a[7] = bag_sp;               /* 0x0A8B7E movem.l (a7)+, a1 */
                    wr8(m, a0 + 0x97u, (uint8_t)(rd8(m, a0 + 0x97u) + 1u)); /* 0x0A8B82 */
                    wr8(m, a0 + 0x97u, (uint8_t)(rd8(m, a0 + 0x97u) & 0x01u)); /* 0x0A8B88 */
                    d0 &= 0xFFFF0000u;              /* 0x0A8B8E */
                    break;
                }
            }
            wr8(m, a0 + 0x98u, (uint8_t)d0);        /* 0x0A8B90 */
            d0 = rd32(m, bag_sp + 0u);              /* 0x0A8B94 movem.l (a7)+, d0-d1/a1 */
            d1 = rd32(m, bag_sp + 4u);
            a1 = rd32(m, bag_sp + 8u);
            r->a[7] = save_a_sp;
            goto pick_col;                          /* 0x0A8B98 */
        }

    use_rng_only:
        {
            uint32_t rng_sp = save_a_sp - 12u;
            r->a[7] = rng_sp;
            wr32(m, rng_sp + 0u, d1);               /* 0x0A8B9A movem.l d1/a1-a2, -(a7) */
            wr32(m, rng_sp + 4u, a1);
            wr32(m, rng_sp + 8u, a2);
            push_long(m, r, 0x000A8BA4u);           /* 0x0A8B9E jsr $f1e.l */
            pb_000F1E_sub(m, r);
            d0 = r->d[0];
            d1 = rd32(m, rng_sp + 0u);              /* 0x0A8BA4 */
            a1 = rd32(m, rng_sp + 4u);
            a2 = rd32(m, rng_sp + 8u);
            r->a[7] = save_a_sp;
        }

    pick_col:
        d3 &= 0xFFFFFF00u;                          /* 0x0A8BA8 clr.b d3 */
        for (;;) {
            d0 = set_word(d0, (uint16_t)d0 & 0x0007u); /* 0x0A8BAA */
            d2 = (d2 & 0xFFFFFF00u) | rd8(m, a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0); /* 0x0A8BAE */
            if ((uint8_t)d2 != 0xFFu) {             /* 0x0A8BB2, 0x0A8BB6 */
                break;
            }
            d4 = set_word(d4, (uint16_t)(d0 + 8u)); /* 0x0A8BB8, 0x0A8BBA */
            d3 = (d3 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d3 + 1u); /* 0x0A8BBE */
            d2 = (d2 & 0xFFFFFF00u) | rd8(m, a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d4); /* 0x0A8BC2 */
            if ((uint8_t)d2 != 0xFFu) {             /* 0x0A8BC6, 0x0A8BCA */
                d0 = set_word(d0, (uint16_t)(d0 + 8u)); /* 0x0A8BE0 */
                break;
            }
            d0 = set_word(d0, (uint16_t)(d0 + 1u)); /* 0x0A8BCE */
            d3 = (d3 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d3 + 1u); /* 0x0A8BD2 */
            if ((uint8_t)d3 == 0x10u) {             /* 0x0A8BD6, 0x0A8BDA */
                goto done_loop;
            } else {                                /* 0x0A8BDE */
            }
        }

        wr8(m, a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0, 0xFFu); /* 0x0A8BE4 */
        wr32(m, a1 + 0u, 0u);                       /* 0x0A8BEA */
        wr32(m, a1 + 4u, 0u);                       /* 0x0A8BEC */
        wr32(m, a1 + 8u, 0u);                       /* 0x0A8BF0 */
        wr32(m, a1 + 12u, 0u);                      /* 0x0A8BF4 */
        d3 = (uint32_t)(uint8_t)d0;                 /* 0x0A8BF8, 0x0A8BFA */
        a3 = 0x000A8E88u;                           /* 0x0A8BFC */
        d3 = set_word(d3, (uint16_t)(d3 << 1));     /* 0x0A8C02 */
        /* DATA 0x0A8E86-0x0A8EA7: 0x0A8E86 pad word + 16-word X-position table read by 0x0A8C04 */
        wr16(m, a1 + 0x0Cu, rd16(m, a3 + (uint32_t)(int32_t)(int16_t)(uint16_t)d3)); /* 0x0A8C04 */
        wr16(m, a1 + 0x0Eu, 0x00E0u);               /* 0x0A8C0A */
        wr8(m, a1 + 5u, (uint8_t)d2);               /* 0x0A8C10 */
        d0 = (d0 & 0xFFFFFF00u) | ((uint8_t)d0 & 0x07u); /* 0x0A8C14 */
        wr8(m, a1 + 4u, (uint8_t)d0);               /* 0x0A8C18 */
        wr8(m, a1 + 0u, 0x88u);                     /* 0x0A8C1C */
        wr8(m, a1 + 8u, 0x7Fu);                     /* 0x0A8C20 */
        wr8(m, a1 + 0x0Au, 0xFFu);                  /* 0x0A8C26 */

        push_long(m, r, a1);                        /* 0x0A8C2C movem.l a1, -(a7) */
        if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {  /* 0x0A8C30, 0x0A8C38 */
            pobj = 0x00413510u;                     /* 0x0A8C3A, 0x0A8C40 */
        } else {
            pobj = 0x00413410u;                     /* 0x0A8C42 */
        }
        d2 = (d2 & 0xFFFFFF00u) | rd8(m, pobj + 0x3Fu); /* 0x0A8C48 */
        a1 = rd32(m, r->a[7]);                      /* 0x0A8C4C movem.l (a7)+, a1 */
        r->a[7] += 4u;

        {
            uint8_t cid = (uint8_t)d2;
            if (cid == 8u) {                        /* 0x0A8C50, 0x0A8C54 */
                /* DATA 0x0A8D60-0x0A8D6F: 2x8 color table for char 8 read by 0x0A8D3C..0x0A8D4C */
                d0 = lookup_char_color(m, r, a0, save_a_sp, d1, a1, 0x000A8D60u); /* 0x0A8D24, 0x0A8D28, 0x0A8D2A, 0x0A8D30, 0x0A8D32, 0x0A8D36, 0x0A8D3C, 0x0A8D42, 0x0A8D44, 0x0A8D48, 0x0A8D4A, 0x0A8D4C, 0x0A8D50 */
                if ((uint8_t)d0 == 0x10u) {         /* 0x0A8D54, 0x0A8D58 */
                    goto random_color;
                }
                goto write_color;                   /* 0x0A8D5C */
            } else if (cid == 9u) {                 /* 0x0A8C58, 0x0A8C5C */
                /* DATA 0x0A8DAC-0x0A8DBB: 2x8 color table for char 9 read by 0x0A8D88..0x0A8D98 */
                d0 = lookup_char_color(m, r, a0, save_a_sp, d1, a1, 0x000A8DACu); /* 0x0A8D70, 0x0A8D74, 0x0A8D76, 0x0A8D7C, 0x0A8D7E, 0x0A8D82, 0x0A8D88, 0x0A8D8E, 0x0A8D90, 0x0A8D94, 0x0A8D96, 0x0A8D98, 0x0A8D9C */
                if ((uint8_t)d0 == 0x10u) {         /* 0x0A8DA0, 0x0A8DA4 */
                    goto random_color;
                }
            L_0A8DA8:
                goto write_color;                   /* 0x0A8DA8 */
            } else if (cid == 1u) {                 /* 0x0A8C60, 0x0A8C64 */
                d0 = (d0 & 0xFFFFFF00u) | 0x24u;    /* 0x0A8E5E */
                goto write_color;
            } else if (cid == 6u) {                 /* 0x0A8C68, 0x0A8C6C */
                /* DATA 0x0A8D14-0x0A8D23: 2x8 color table for char 6 read by 0x0A8CF0..0x0A8D00 */
                d0 = lookup_char_color(m, r, a0, save_a_sp, d1, a1, 0x000A8D14u); /* 0x0A8CD8, 0x0A8CDC, 0x0A8CDE, 0x0A8CE4, 0x0A8CE6, 0x0A8CEA, 0x0A8CF0, 0x0A8CF6, 0x0A8CF8, 0x0A8CFC, 0x0A8CFE, 0x0A8D00, 0x0A8D04 */
                if ((uint8_t)d0 == 0x10u) {         /* 0x0A8D08, 0x0A8D0C */
                    goto random_color;
                }
                goto write_color;                   /* 0x0A8D10 */
            } else if (cid == 7u) {                 /* 0x0A8C70, 0x0A8C74 */
                /* DATA 0x0A8CC8-0x0A8CD7: 2x8 color table for char 7 read by 0x0A8CA4..0x0A8CB4 */
                d0 = lookup_char_color(m, r, a0, save_a_sp, d1, a1, 0x000A8CC8u); /* 0x0A8C8C, 0x0A8C90, 0x0A8C92, 0x0A8C98, 0x0A8C9A, 0x0A8C9E, 0x0A8CA4, 0x0A8CAA, 0x0A8CAC, 0x0A8CB0, 0x0A8CB2, 0x0A8CB4, 0x0A8CB8 */
                if ((uint8_t)d0 == 0x10u) {         /* 0x0A8CBC, 0x0A8CC0 */
                    goto random_color;
                }
                goto write_color;                   /* 0x0A8CC4 */
            } else if (cid == 3u) {                 /* 0x0A8C78, 0x0A8C7C */
                /* DATA 0x0A8E3C-0x0A8E4B: 2x8 color table for char 3 read by 0x0A8E20..0x0A8E30 */
                d0 = lookup_char_color(m, r, a0, save_a_sp, d1, a1, 0x000A8E3Cu); /* 0x0A8E08, 0x0A8E0C, 0x0A8E0E, 0x0A8E14, 0x0A8E16, 0x0A8E1A, 0x0A8E20, 0x0A8E26, 0x0A8E28, 0x0A8E2C, 0x0A8E2E, 0x0A8E30, 0x0A8E34 */
                goto write_color;                   /* 0x0A8E38 */
            } else if (cid == 2u) {                 /* 0x0A8C80, 0x0A8C84 */
                /* DATA 0x0A8DF8-0x0A8E07: 2x8 color table for char 2 read by 0x0A8DD4..0x0A8DE4 */
                d0 = lookup_char_color(m, r, a0, save_a_sp, d1, a1, 0x000A8DF8u); /* 0x0A8DBC, 0x0A8DC0, 0x0A8DC2, 0x0A8DC8, 0x0A8DCA, 0x0A8DCE, 0x0A8DD4, 0x0A8DDA, 0x0A8DDC, 0x0A8DE0, 0x0A8DE2, 0x0A8DE4, 0x0A8DE8 */
                if ((uint8_t)d0 == 0x10u) {         /* 0x0A8DEC, 0x0A8DF0 */
                    goto random_color;
                }
                goto write_color;                   /* 0x0A8DF4 */
            } else {                                /* 0x0A8C88 */
                goto random_color;
            }

        random_color:
            push_long(m, r, d1);                    /* 0x0A8E4C movem.l d1, -(a7) */
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->d[3] = d3;
            r->d[4] = d4;
            r->a[1] = a1;
            r->a[2] = a2;
            r->a[3] = a3;
            push_long(m, r, 0x000A8E56u);           /* 0x0A8E50 jsr $a7cfc.l */
            rc = Pb_0A7CFC(m, r);
            if (rc < 0) {
                return rc;
            }
            d0 = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[1]; /* 0x0A8E56 */
            d1 = rd32(m, r->a[7]);                  /* 0x0A8E58 movem.l (a7)+, d1 */
            r->a[7] += 4u;
            d2 = r->d[2];
            d3 = r->d[3];
            d4 = r->d[4];
            a1 = r->a[1];
            a2 = r->a[2];
            a3 = r->a[3];                           /* 0x0A8E5C */
        }

    write_color:
        wr8(m, a1 + 2u, (uint8_t)d0);               /* 0x0A8E62 */
        wr16(m, 0x0041F7B2u, (uint16_t)(rd16(m, 0x0041F7B2u) + 1u)); /* 0x0A8E66 */
        wr32(m, 0x0041F768u, rd32(m, 0x0041F768u) + 0x10u); /* 0x0A8E6E */

        d1 = set_word(d1, (uint16_t)(d1 - 1u));     /* 0x0A8E78 dbra d1, $a8a82 */
        if ((uint16_t)d1 == 0xFFFFu) {
            break;
        }
    }

done_loop:
    d1 = set_word(d1, (uint16_t)(d1 + 1u));         /* 0x0A8E7C addi.w #$1, d1 */
    a1 = rd32(m, save_a_sp + 0u);                   /* 0x0A8E80 movem.l (a7)+, a1-a3 */
    a2 = rd32(m, save_a_sp + 4u);
    a3 = rd32(m, save_a_sp + 8u);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    if (seg_entry) {
        r->pc = rd32(m, save_a_sp + 12u);
    }
    r->a[7] = save_a_sp + 16u;                      /* 0x0A8E84 rts */
    return 0;
}
