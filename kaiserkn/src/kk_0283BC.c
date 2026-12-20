/* ROM 0x0283BC: Slide-in character banner/portrait task with trailing ghosts. */
#include "kk_auto.h"

int Kk_0283BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0, d2, d3, d4, d5, d6, a0, a3;
    uint16_t d0w, d1w, d7w, id, w1, w2;
    int32_t s0, s1, spd, delta;

    switch (r->pc) {
    case 0x0283BCu: goto L_0283BC;
    case 0x028484u: goto L_028484;
    case 0x0285B8u: goto L_0285B8;
    case 0x028602u: goto L_028602;
    default: return -1;
    }

L_0283BC:
    d0 = rd8(m, r->a[7]);                                          /* 0x0283BC..0x0283BE moveq #0,d0 ; move.b (a7),d0 */
    r->d[0] = d0;
    push_long(m, r, r->a[6]);                                      /* 0x0283C0 link.w a6,#$ffd0 */
    r->a[6] = r->a[7];
    r->a[7] -= 0x30u;
    wr16(m, r->a[6] - 0x14u, (uint16_t)d0);                        /* 0x0283C4 move.w d0,-$14(a6) */
    d1w = (uint16_t)d0;                                            /* 0x0283C8 move.w d0,d1 */
    d1w = (uint16_t)(d1w + d1w);                                   /* 0x0283CA add.w d1,d1 */
    d0w = (uint16_t)((uint16_t)d0 + d1w);                          /* 0x0283CC add.w d1,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    a0 = 0x00028326u + (uint32_t)(int32_t)(int16_t)d0w * 2u;       /* 0x0283CE lea.l $ff56(pc,d0.w*2),a0 */
    wr16(m, r->a[6] - 0x30u, 0x0111u);                             /* 0x0283D4 move.w #$111,-$30(a6) */
    wr16(m, r->a[6] - 0x2Eu, 0x00BEu);                             /* 0x0283DA move.w #$be,-$2e(a6) */
    if (rd16(m, 0x001FFFFEu) == 2u) {                              /* 0x0283E0..0x0283E8 */
        /* 0x0283EA (no capture reaches it yet, not counted) */
        a0 = 0x0002836Eu + (uint32_t)(int32_t)(int16_t)d0w * 2u;   /* 0x0283EA lea.l $2836e(pc,d0.w*2),a0 */
        wr16(m, r->a[6] - 0x30u, 0x0118u);                         /* 0x0283EE move.w #$118,-$30(a6) */
        wr16(m, r->a[6] - 0x2Eu, 0x0096u);                         /* 0x0283F4 move.w #$96,-$2e(a6) */
    }
    d0w = (uint16_t)(rd16(m, a0) + 0x10u);                         /* 0x0283FA..0x0283FC */
    a0 += 2u;
    d0 = ((uint32_t)d0w << 16) | 0x8000u;                          /* 0x028400..0x028402 swap d0 ; move.w #$8000,d0 */
    r->d[0] = d0;
    wr32(m, r->a[6] - 0x1Cu, d0);                                  /* 0x028406 move.l d0,-$1c(a6) */
    wr32(m, r->a[6] - 0x20u, 0u);                                  /* 0x02840A clr.l -$20(a6) */
    w1 = rd16(m, a0); a0 += 2u;                                    /* 0x02840E move.w (a0)+,-$18(a6) */
    wr16(m, r->a[6] - 0x18u, w1);
    w2 = rd16(m, a0); a0 += 2u;                                    /* 0x028412 move.w (a0)+,-$16(a6) */
    wr16(m, r->a[6] - 0x16u, w2);
    r->a[0] = a0;

    d0w = rd16(m, r->a[6] - 0x14u);                                /* 0x028416 move.w -$14(a6),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 5u) {                                               /* 0x02841A..0x02841E */
        /* 0x028488 (no capture reaches it yet, not counted) */
        goto L_028488;
    }
    if (rd16(m, 0x001FFFFEu) == 2u) {                              /* 0x028420..0x028428 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x02842A subq.w #$1,d0 */
        r->d[0] = set_word(r->d[0], d0w);
    }
    if (d0w == 0x0Bu) {                                            /* 0x02842C..0x028430 */
        goto L_028488;
    }

    s0 = (int32_t)rd32(m, r->a[6] - 0x1Cu);                        /* 0x028432 move.l -$1c(a6),d0 */
    s1 = (int32_t)rd32(m, r->a[6] - 0x20u);                        /* 0x028436 move.l -$20(a6),d1 */
    s0 = (s0 - s1) >> 3;                                           /* 0x02843A..0x02843C sub.l d1,d0 ; asr.l #$3,d0 */
    if (s0 < 0x8000) {                                             /* 0x02843E..0x028444 */
        s0 = 0x8000;                                               /* 0x028446 move.l #$8000,d0 */
    }
    s1 += s0;                                                      /* 0x02844C add.l d0,d1 */
    if (s1 > (int32_t)rd32(m, r->a[6] - 0x1Cu)) {                  /* 0x02844E..0x028452 */
        s1 = (int32_t)rd32(m, r->a[6] - 0x1Cu);                    /* 0x028454 move.l -$1c(a6),d1 */
    }
    wr32(m, r->a[6] - 0x20u, (uint32_t)s1);                        /* 0x028458 move.l d1,-$20(a6) */
    r->d[1] = (uint32_t)s1;
    d0 = set_word((uint32_t)s0, rd16(m, r->a[6] - 0x18u));         /* 0x02845C move.w -$18(a6),d0 */
    d2 = set_word(r->d[2], (uint16_t)(rd16(m, r->a[6] - 0x30u) - rd16(m, r->a[6] - 0x20u))); /* 0x028460..0x028464 */
    d3 = set_word(r->d[3], rd16(m, r->a[6] - 0x2Eu));              /* 0x028468 move.w -$2e(a6),d3 */
    d4 = rd16(m, r->a[6] - 0x16u);                                 /* 0x02846C..0x02846E moveq #0,d4 ; move.w -$16(a6),d4 */
    d5 = set_word(r->d[5], 0x0322u);                               /* 0x028472 move.w #$322,d5 */
    r->d[0] = d0;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    push_long(m, r, 0x0002847Cu);                                  /* 0x028476 jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x02847C move.w #$1,-(a7) */
    push_long(m, r, 0x00028484u);                                  /* 0x028480 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_028484:
    r->a[7] += 2u;                                                 /* 0x028484 addq.l #$2,a7 */
    s0 = (int32_t)rd32(m, r->a[6] - 0x1Cu);                        /* 0x028432 move.l -$1c(a6),d0 */
    s1 = (int32_t)rd32(m, r->a[6] - 0x20u);                        /* 0x028436 move.l -$20(a6),d1 */
    s0 = (s0 - s1) >> 3;                                           /* 0x02843A..0x02843C sub.l d1,d0 ; asr.l #$3,d0 */
    if (s0 < 0x8000) {                                             /* 0x02843E..0x028444 */
        s0 = 0x8000;                                               /* 0x028446 move.l #$8000,d0 */
    }
    s1 += s0;                                                      /* 0x02844C add.l d0,d1 */
    if (s1 > (int32_t)rd32(m, r->a[6] - 0x1Cu)) {                  /* 0x02844E..0x028452 */
        s1 = (int32_t)rd32(m, r->a[6] - 0x1Cu);                    /* 0x028454 move.l -$1c(a6),d1 */
    }
    wr32(m, r->a[6] - 0x20u, (uint32_t)s1);                        /* 0x028458 move.l d1,-$20(a6) */
    r->d[1] = (uint32_t)s1;
    d0 = set_word((uint32_t)s0, rd16(m, r->a[6] - 0x18u));         /* 0x02845C move.w -$18(a6),d0 */
    d2 = set_word(r->d[2], (uint16_t)(rd16(m, r->a[6] - 0x30u) - rd16(m, r->a[6] - 0x20u))); /* 0x028460..0x028464 */
    d3 = set_word(r->d[3], rd16(m, r->a[6] - 0x2Eu));              /* 0x028468 move.w -$2e(a6),d3 */
    d4 = rd16(m, r->a[6] - 0x16u);                                 /* 0x02846C..0x02846E */
    d5 = set_word(r->d[5], 0x0322u);                               /* 0x028472 move.w #$322,d5 */
    r->d[0] = d0;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    push_long(m, r, 0x0002847Cu);                                  /* 0x028476 jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x02847C move.w #$1,-(a7) */
    push_long(m, r, 0x00028484u);                                  /* 0x028480 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_028488:
    wr16(m, r->a[6] - 0x02u, 8u);                                  /* 0x028488 move.w #$8,-$2(a6) */
    wr32(m, r->a[6] - 0x10u, 0u);                                  /* 0x02848E clr.l -$10(a6) */
    wr32(m, r->a[6] - 0x0Cu, 0u);                                  /* 0x028492 clr.l -$c(a6) */
    goto L_028496;

L_0285B8:
    r->a[7] += 2u;                                                 /* 0x0285B8 addq.l #$2,a7 */
    goto L_028496;

L_028602:
    r->a[7] += 2u;                                                 /* 0x028602 addq.l #$2,a7 */
    goto L_028496;

L_028496:
    s0 = (int32_t)rd32(m, r->a[6] - 0x1Cu);                        /* 0x028496 move.l -$1c(a6),d0 */
    s1 = (int32_t)rd32(m, r->a[6] - 0x20u);                        /* 0x02849A move.l -$20(a6),d1 */
    s0 = (s0 - s1) >> 3;                                           /* 0x02849E..0x0284A0 */
    if (s0 < 0x8000) {                                             /* 0x0284A2..0x0284A8 */
        s0 = 0x8000;                                               /* 0x0284AA move.l #$8000,d0 */
    }
    s1 += s0;                                                      /* 0x0284B0 add.l d0,d1 */
    if (s1 > (int32_t)rd32(m, r->a[6] - 0x1Cu)) {                  /* 0x0284B2..0x0284B6 */
        s1 = (int32_t)rd32(m, r->a[6] - 0x1Cu);                    /* 0x0284B8 move.l -$1c(a6),d1 */
    }
    wr32(m, r->a[6] - 0x20u, (uint32_t)s1);                        /* 0x0284BC move.l d1,-$20(a6) */
    r->d[1] = (uint32_t)s1;
    id = rd16(m, r->a[6] - 0x14u);
    d0 = set_word((uint32_t)s0, rd16(m, r->a[6] - 0x18u));         /* 0x0284C0 move.w -$18(a6),d0 */
    d2 = set_word(r->d[2], (uint16_t)(rd16(m, r->a[6] - 0x30u) - rd16(m, r->a[6] - 0x20u))); /* 0x0284C4..0x0284C8 */
    d3 = set_word(r->d[3], rd16(m, r->a[6] - 0x2Eu));              /* 0x0284CC move.w -$2e(a6),d3 */
    d4 = rd16(m, r->a[6] - 0x16u);                                 /* 0x0284D0..0x0284D2 */
    d5 = set_word(r->d[5], (id == 5u) ? 0x0320u : 0x0322u);        /* 0x0284D6..0x0284E2 */
    r->d[0] = d0;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    push_long(m, r, 0x000284ECu);                                  /* 0x0284E6 jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) {
        return -1;
    }

    if (id != 5u) {                                                /* 0x0284EC..0x0284F2 */
        if (rd16(m, 0x001FFFFEu) == 2u) {                          /* 0x0284F4..0x0284FC */
            r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 7u)); /* 0x028508 subq.w #$7,d2 */
        } else {
            r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x25u)); /* 0x0284FE subi.w #$25,d2 */
            r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - 0x20u)); /* 0x028502 subi.w #$20,d3 */
        }
        r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + 2u)); /* 0x02850A addq.w #$2,d4 */
        r->d[0] = set_word(r->d[0], 0x14C5u);                      /* 0x02850C move.w #$14c5,d0 */
        push_long(m, r, 0x00028516u);                              /* 0x028510 jsr $3e3c.l */
        if (Kk_003E3C(m, r) < 0) {
            return -1;
        }
    }

    {
        uint16_t cnt = (uint16_t)(rd16(m, r->a[6] - 0x02u) - 1u);  /* 0x028516 subq.w #$1,-$2(a6) */
        wr16(m, r->a[6] - 0x02u, cnt);
        if ((int16_t)cnt < 0) {                                    /* 0x02851A bpl.b $2856c */
            s0 = (int32_t)rd32(m, r->a[6] - 0x20u);                /* 0x02851C move.l -$20(a6),d0 */
            s1 = (int32_t)rd32(m, r->a[6] - 0x10u);                /* 0x028520 move.l -$10(a6),d1 */
            s0 = (s0 - s1) >> 3;                                   /* 0x028524..0x028526 */
            spd = (int32_t)rd32(m, r->a[6] - 0x0Cu);               /* 0x028528 cmp.l -$c(a6),d0 */
            if (s0 < spd) {                                        /* 0x02852C bge.b $2853e */
                if (s0 < 0x8000) {                                 /* 0x02852E..0x028534 */
                    s0 = 0x8000;                                   /* 0x028536 move.l #$8000,d0 */
                }
            } else {
                int32_t inc = (id == 5u) ? 0x4000 : 0xB000;        /* 0x02853E..0x02854C */
                r->d[2] = (uint32_t)inc;
                s0 = spd + inc;                                    /* 0x028552..0x028556 */
                wr32(m, r->a[6] - 0x0Cu, (uint32_t)s0);            /* 0x028558 move.l d0,-$c(a6) */
            }
            s1 += s0;                                              /* 0x02855C add.l d0,d1 */
            if (s1 > (int32_t)rd32(m, r->a[6] - 0x20u)) {          /* 0x02855E..0x028562 */
                s1 = (int32_t)rd32(m, r->a[6] - 0x20u);            /* 0x028564 move.l -$20(a6),d1 */
            }
            wr32(m, r->a[6] - 0x10u, (uint32_t)s1);                /* 0x028568 move.l d1,-$10(a6) */
            r->d[0] = (uint32_t)s0;
            r->d[1] = (uint32_t)s1;
        }
    }

    if (id != 5u) {                                                /* 0x02856C..0x028572 */
        d7w = 0x000Eu;                                             /* 0x028574 moveq #$e,d7 */
        delta = (int32_t)rd32(m, r->a[6] - 0x20u) - (int32_t)rd32(m, r->a[6] - 0x10u); /* 0x028576..0x02857A */
        a3 = (uint32_t)(delta >> 4);                               /* 0x02857E..0x028580 asr.l #$4,d6 ; movea.l d6,a3 */
        d6 = (rd32(m, r->a[6] - 0x30u) & 0xFFFF0000u) | 0x8000u;   /* 0x028582..0x028586 */
        d6 -= rd32(m, r->a[6] - 0x20u);                            /* 0x02858A sub.l -$20(a6),d6 */
        do {
            d6 += a3;                                              /* 0x02858E add.l a3,d6 */
            r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x18u)); /* 0x028590 move.w -$18(a6),d0 */
            r->d[2] = (d6 >> 16) | (d6 << 16);                     /* 0x028594..0x028596 move.l d6,d2 ; swap d2 */
            r->d[3] = set_word(r->d[3], rd16(m, r->a[6] - 0x2Eu)); /* 0x028598 move.w -$2e(a6),d3 */
            r->d[4] = 0x0000FFFFu;                                 /* 0x02859C..0x02859E moveq #0,d4 ; move.w #$ffff,d4 */
            r->d[5] = set_word(r->d[5], 0x0322u);                  /* 0x0285A2 move.w #$322,d5 */
            r->d[6] = d6;
            r->a[3] = a3;
            push_long(m, r, 0x000285ACu);                          /* 0x0285A6 jsr $3e3c.l */
            if (Kk_003E3C(m, r) < 0) {
                return -1;
            }
        } while (d7w-- != 0u);                                     /* 0x0285AC dbra d7,$2858e */
        r->d[7] = d7w;
        push_word(m, r, 1u);                                       /* 0x0285B0 move.w #$1,-(a7) */
        push_long(m, r, 0x000285B8u);                              /* 0x0285B4 jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }

    d7w = 6u;                                                      /* 0x0285BE moveq #$6,d7 */
    delta = (int32_t)rd32(m, r->a[6] - 0x20u) - (int32_t)rd32(m, r->a[6] - 0x10u); /* 0x0285C0..0x0285C4 */
    a3 = (uint32_t)(delta >> 3);                                   /* 0x0285C8..0x0285CA asr.l #$3,d6 ; movea.l d6,a3 */
    d6 = (rd32(m, r->a[6] - 0x30u) & 0xFFFF0000u) | 0x8000u;       /* 0x0285CC..0x0285D0 */
    d6 -= rd32(m, r->a[6] - 0x20u);                                /* 0x0285D4 sub.l -$20(a6),d6 */
    do {
        d6 += a3;                                                  /* 0x0285D8 add.l a3,d6 */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x18u));     /* 0x0285DA move.w -$18(a6),d0 */
        r->d[2] = (d6 >> 16) | (d6 << 16);                         /* 0x0285DE..0x0285E0 move.l d6,d2 ; swap d2 */
        r->d[3] = set_word(r->d[3], rd16(m, r->a[6] - 0x2Eu));     /* 0x0285E2 move.w -$2e(a6),d3 */
        r->d[4] = 0x0000FFFEu;                                     /* 0x0285E6..0x0285E8 moveq #0,d4 ; move.w #$fffe,d4 */
        r->d[5] = set_word(r->d[5], 0x0320u);                      /* 0x0285EC move.w #$320,d5 */
        r->d[6] = d6;
        r->a[3] = a3;
        push_long(m, r, 0x000285F6u);                              /* 0x0285F0 jsr $3e3c.l */
        if (Kk_003E3C(m, r) < 0) {
            return -1;
        }
    } while (d7w-- != 0u);                                         /* 0x0285F6 dbra d7,$285d8 */
    r->d[7] = d7w;
    push_word(m, r, 1u);                                           /* 0x0285FA move.w #$1,-(a7) */
    push_long(m, r, 0x00028602u);                                  /* 0x0285FE jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
