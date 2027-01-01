/* ROM 0x0ABDAE: Draw ceiling bar and full 15-row playfield bubble grid. */
#include "pb_auto.h"

/* partial 0x0ADFE2: draw sprite via Pb_0AE008 with D3.b=0. */
static int pb_0ADFE2_sub(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[3]);                       /* 0x0ADFE2 movem.l d3, -(a7) */
    r->d[3] &= 0xFFFFFF00u;                         /* 0x0ADFE6 clr.b d3 */
    push_long(m, r, 0x000ADFEAu);                   /* 0x0ADFE8 bsr.b $ae008 */
    if (Pb_0AE008(m, r) < 0) return -1;
    r->d[3] = rd32(m, r->a[7]);                     /* 0x0ADFEA movem.l (a7)+, d3 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0ADFEE rts */
    return 0;
}

/* partial 0x0AE0BE: fetch first frame pointer A1 and base ID D2.w for animation index D2.w. */
static int pb_0AE0BE_sub(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    int16_t d2w = (int16_t)(r->d[2] & 0xFFFFu);
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)d2w * 4)); /* 0x0AE0BE 0x0AE0C4 */
    uint16_t d2 = rd16(m, a1);                      /* 0x0AE0C8 move.w (a1), d2 */
    r->d[2] = set_word(r->d[2], d2);
    if (d2 == 0xFFFFu) {                            /* 0x0AE0CA */
        /* 0x0AE0D0..0x0AE0DA (no capture reaches it yet, not counted) */
        d2 = (uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x108u);
        r->d[2] = d2;
    }
    a1 += 4u;                                       /* 0x0AE0DE */
    r->a[1] = rd32(m, a1);                          /* 0x0AE0E4 */
    r->a[7] += 4u;                                  /* 0x0AE0E6 rts */
    return 0;
}

/* partial 0x0AE0E8: advance animation timer/frame on object A0 for table entry D2.w -> A1/D2.w. */
static int pb_0AE0E8_sub(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    r->a[7] -= 8u;                                  /* 0x0AE0E8 movem.l d0-d1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u));     /* 0x0AE0EC bclr.b #$2, (a0) */
    int16_t d2w = (int16_t)(r->d[2] & 0xFFFFu);
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)d2w * 4)); /* 0x0AE0F0 0x0AE0F6 */
    uint16_t d2 = rd16(m, a1);                      /* 0x0AE0FA */
    a1 += 2u;
    r->d[2] = set_word(r->d[2], d2);
    if (d2 == 0xFFFFu) {                            /* 0x0AE0FC */
        d2 = (uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x108u); /* 0x0AE102..0x0AE10C */
        r->d[2] = d2;
    }
    uint8_t d0b = rd8(m, a1);                       /* 0x0AE110 move.b (a1)+, d0 */
    a1 += 1u;
    if (d0b == 0u) {                                /* 0x0AE112 */
        r->d[2] = set_word(r->d[2], 0xFFFFu);       /* 0x0AE152 (no capture reaches it yet, not counted) */
        r->a[1] = a1;
    } else {
        uint8_t d1b = rd8(m, a1);                   /* 0x0AE114 move.b (a1)+, d1 */
        a1 += 1u;
        if (d1b != 0u && d1b > rd8(m, a0 + 7u)) {   /* 0x0AE116 0x0AE118 0x0AE11E */
            wr8(m, a0 + 7u, (uint8_t)(rd8(m, a0 + 7u) + 1u)); /* 0x0AE120 */
        } else {
            wr8(m, a0 + 7u, 0u);                    /* 0x0AE128 */
            wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u)); /* 0x0AE12C */
        }
        if (d0b <= rd8(m, a0 + 6u)) {               /* 0x0AE132 0x0AE138 */
            wr8(m, a0 + 7u, 0u);                    /* 0x0AE13A */
            wr8(m, a0 + 6u, 0u);                    /* 0x0AE13E */
            wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u)); /* 0x0AE142 */
        }
        uint32_t idx = (uint32_t)rd8(m, a0 + 6u);   /* 0x0AE146 0x0AE148 */
        r->a[1] = rd32(m, a1 + idx * 4u);           /* 0x0AE14C */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AE156 movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x0AE15A rts */
    return 0;
}

/* partial 0x000F1E: advance LCG RNG at A5-0x250A and return swapped long in D0. */
static int pb_000F1E_sub(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;
    uint32_t d0 = (uint32_t)((int32_t)rd32(m, addr) * 7) + 5u; /* 0x000F1E..0x000F2A */
    wr32(m, addr, d0);                              /* 0x000F2C move.l d0, -$250a(a5) */
    r->d[0] = (d0 >> 16) | (d0 << 16);              /* 0x000F30 swap d0 */
    r->a[7] += 4u;                                  /* 0x000F32 rts */
    return 0;
}

/* partial 0x0AC426: animate bubble A0 in mode 2 using tables at 0x0AC720. */
static int pb_0AC426_sub(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t type = rd8(m, a0 + 2u);                 /* 0x0AC426 0x0AC428 */
    uint16_t d0w, d2w, d4w;
    uint32_t a2;

    if (type >= 9u) {                               /* 0x0AC42C 0x0AC430 */
        if (type >= 0x25u) {                        /* 0x0AC4FC 0x0AC500 */
            d2w = (uint8_t)((uint8_t)(type - 0x25u) + 0xD8u); /* 0x0AC502..0x0AC506 */
        } else {
            d2w = (uint16_t)((uint16_t)type - 0x0018u); /* 0x0AC50C */
        }
        r->d[2] = (uint32_t)d2w;
        push_long(m, r, 0x000AC516u);               /* 0x0AC510 */
        if (pb_0AE0E8_sub(m, r) < 0) return -1;
        r->a[7] += 4u;                              /* 0x0AC516 rts */
        return 0;
    }

    a2 = 0x000AC720u;                               /* 0x0AC434 lea $ac720.l, a2 */
    if (rd16(m, 0x0041F76Eu) == 2u) {               /* 0x0AC43A 0x0AC442 */
        d0w = (uint16_t)((rd16(m, 0x0041F804u) & 1u) + 1u); /* 0x0AC454..0x0AC45E */
    } else if (rd16(m, 0x0041F76Cu) == 1u) {        /* 0x0AC444 0x0AC44C (no capture reaches it yet, not counted) */
        d0w = 0u;                                   /* 0x0AC44E (no capture reaches it yet, not counted) */
    } else {
        d0w = (uint16_t)((rd16(m, 0x0041F806u) & 1u) + 1u); /* 0x0AC464..0x0AC46E (no capture reaches it yet, not counted) */
    }
    a2 = rd32(m, a2 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x0AC472 */
    d2w = (uint16_t)(((uint16_t)type - 1u) << 3);   /* 0x0AC476..0x0AC480 */
    a2 += (uint32_t)(int32_t)(int16_t)d2w;          /* 0x0AC482 */
    r->d[0] = set_word(r->d[0], d0w);

    if ((rd8(m, a0) & 0x18u) != 0u) {               /* 0x0AC484..0x0AC48A */
        d4w = 0u;                                   /* 0x0AC48C */
        d2w = rd16(m, a2);                          /* 0x0AC48E */
        r->d[4] = set_word(r->d[4], d4w);
        r->d[2] = (uint32_t)d2w;
        push_long(m, r, a2);                        /* 0x0AC492 movem.l a2, -(a7) */
        push_long(m, r, 0x000AC4F2u);               /* 0x0AC4EC jsr $ae0be */
        pb_0AE0BE_sub(m, r);
    } else {
        if ((rd8(m, a0 + 1u) & 0x08u) != 0u) {      /* 0x0AC49A 0x0AC4A0 */
            wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & ~0x08u)); /* 0x0AC4A2 */
            push_long(m, r, 0x000AC4AEu);           /* 0x0AC4A8 */
            pb_000F1E_sub(m, r);
            d4w = (uint16_t)(r->d[0] & 3u);         /* 0x0AC4AE 0x0AC4B0 */
            if (d4w == 3u) d4w = 2u;                /* 0x0AC4B4 0x0AC4BA (no capture reaches it yet, not counted) */
            wr8(m, a0 + 8u, (uint8_t)d4w);          /* 0x0AC4BE */
        }
        d4w = rd8(m, a0 + 8u);                      /* 0x0AC4C2 0x0AC4C4 */
        d2w = rd16(m, a2 + (uint32_t)((int32_t)(int16_t)d4w * 2)); /* 0x0AC4C8 */
        r->d[4] = (uint32_t)d4w;
        r->d[2] = (uint32_t)d2w;
        push_long(m, r, a2);                        /* 0x0AC4CC movem.l a2, -(a7) */
        if ((rd8(m, a0 + 1u) & 0x10u) != 0u) {      /* 0x0AC4D0 0x0AC4D6 */
            push_long(m, r, 0x000AC4DEu);           /* 0x0AC4D8 */
            pb_0AE0E8_sub(m, r);
            if ((rd8(m, a0) & 0x04u) != 0u) {       /* 0x0AC4DE 0x0AC4E2 */
                wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & ~0x10u)); /* 0x0AC4E4 (no capture reaches it yet, not counted) */
            }
        } else {
            push_long(m, r, 0x000AC4F2u);           /* 0x0AC4EC */
            pb_0AE0BE_sub(m, r);
        }
    }

    a2 = rd32(m, r->a[7]);                          /* 0x0AC4F2 movem.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[2] = a2;
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 6u));  /* 0x0AC4F6 */
    r->a[7] += 4u;                                  /* 0x0AC516 rts */
    return 0;
}

int Pb_0ABDAE(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 20u;                                 /* 0x0ABDAE movem.l a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    push_long(m, r, 0x000ABDB6u);                   /* 0x0ABDB2 bsr.w $ac052 */
    if (Pb_0AC052(m, r) < 0) return -1;

    wr16(m, 0x0041F7B4u, rd16(m, r->a[0] + 0x1Au)); /* 0x0ABDB6 */
    r->a[0] = r->a[4];                              /* 0x0ABDBE movea.l a4, a0 */
    r->d[2] = set_word(r->d[2], 0x000Eu);           /* 0x0ABDC0 move.w #$e, d2 */

    for (;;) {
        push_long(m, r, r->d[2]);                   /* 0x0ABDC4 movem.l d2, -(a7) */
        uint32_t d3 = (uint32_t)rd8(m, 0x0041F828u); /* 0x0ABDC8 0x0ABDCA */
        r->d[3] = d3;
        if (d3 == 0u) {                             /* 0x0ABDD0 */
            r->d[2] = rd32(m, r->a[7]);             /* 0x0ABDD4 movem.l (a7)+, d2 */
            r->a[7] += 4u;
            break;                                  /* 0x0ABDD8 bra.w $ac00e */
        }
        d3 = (uint32_t)(uint16_t)(d3 - 1u);         /* 0x0ABDDC subi.w #$1, d3 */
        r->d[3] = d3;
        r->d[0] &= 0xFFFF0000u;                     /* 0x0ABDE0 clr.w d0 */

        for (;;) {
            uint32_t a0 = r->a[0];
            r->a[7] -= 8u;                          /* 0x0ABDE2 movem.l d3/a0, -(a7) */
            wr32(m, r->a[7] + 0u, r->d[3]);
            wr32(m, r->a[7] + 4u, r->a[0]);

            int do_0abfa2 = 0;
            int do_0abf7a = 0;
            int skip_to_0abff0 = 0;
            if ((rd8(m, a0) & 0x80u) == 0u) {       /* 0x0ABDE6 */
                do_0abf7a = 1;                      /* 0x0ABDEA beq.w $abf7a */
            } else {
                if (rd16(m, 0x0041F76Cu) == 1u) {   /* 0x0ABDEE 0x0ABDF6 */
                    goto at_0abee6;
                }
                if (rd16(m, 0x0041F772u) == 1u) {   /* 0x0ABDFA 0x0ABE02 */
                    uint32_t save_d03 = r->a[7] - 16u;
                    r->a[7] = save_d03;             /* 0x0ABE06 movem.l d0-d3, -(a7) */
                    wr32(m, save_d03 + 0u, r->d[0]);
                    wr32(m, save_d03 + 4u, r->d[1]);
                    wr32(m, save_d03 + 8u, r->d[2]);
                    wr32(m, save_d03 + 12u, r->d[3]);

                    if ((rd8(m, a0 + 1u) & 0x02u) != 0u) { /* 0x0ABE0A */
                        if ((rd8(m, a0 + 1u) & 0x04u) == 0u) { /* 0x0ABE12 */
                            goto pop_d03_next;      /* 0x0ABE18 beq.w $abede */
                        }
                        r->d[2] = set_word(r->d[2], 0x008Bu); /* 0x0ABE1C */
                        push_long(m, r, 0x000ABE26u); /* 0x0ABE20 jsr $ae0e8 */
                        if (pb_0AE0E8_sub(m, r) < 0) return -1;
                        uint8_t b2 = rd8(m, a0 + 2u); /* 0x0ABE26 */
                        if (b2 == 0x21u) {          /* 0x0ABE2C */
                            r->d[2] = set_word(r->d[2], 0x010Au); /* 0x0ABE2E */
                            goto check_0abe4e;      /* 0x0ABE32 */
                        } else if (b2 == 0x24u) {   /* 0x0ABE34 0x0ABE3A */
                            r->d[2] = set_word(r->d[2], 0x010Eu); /* 0x0ABE3C */
                            goto check_0abe4e;      /* 0x0ABE40 */
                        } else if (b2 == 0x23u) {   /* 0x0ABE42 0x0ABE48 */
                            r->d[2] = set_word(r->d[2], 0x010Bu); /* 0x0ABE4A */
                        }
                    check_0abe4e:
                        if ((rd8(m, a0) & 0x04u) != 0u) { /* 0x0ABE4E */
                            wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u)); /* 0x0ABE54 */
                            wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & ~0x04u)); /* 0x0ABE58 */
                            wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & ~0x02u)); /* 0x0ABE5E */
                            wr8(m, a0 + 6u, 0u);    /* 0x0ABE64 */
                            wr8(m, a0 + 7u, 0u);    /* 0x0ABE68 */
                            r->d[0] = rd32(m, save_d03 + 0u); /* 0x0ABE6C */
                            r->d[1] = rd32(m, save_d03 + 4u);
                            r->d[2] = rd32(m, save_d03 + 8u);
                            r->d[3] = rd32(m, save_d03 + 12u);
                            r->a[7] = save_d03 + 16u;
                            goto at_0abee6;         /* 0x0ABE70 bra.b $abee6 */
                        }
                        if (rd8(m, a0 + 6u) >= 6u) { /* 0x0ABE52 0x0ABEBE 0x0ABEC4 */
                            r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x0Cu)); /* 0x0ABED0 */
                        } else {
                            r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a0 + 0x0Cu) - 8u)); /* 0x0ABEC6 0x0ABECA */
                            goto draw_0abed4;       /* 0x0ABECE */
                        }
                        goto draw_0abed4;
                    } else {
                        if (rd8(m, a0 + 5u) == 0u) { /* 0x0ABE10 0x0ABE72 */
                            goto pop_d03_next;      /* 0x0ABE76 */
                        }
                        uint8_t b2 = rd8(m, a0 + 2u); /* 0x0ABE7A */
                        if (b2 == 0u) {
                            goto pop_d03_next;      /* 0x0ABE80 */
                        }
                        if (b2 == 0xFFu) {          /* 0x0ABE84 */
                            goto pop_d03_next;      /* 0x0ABE8A */
                        }
                        if (rd16(m, 0x0041F76Eu) == 2u) { /* 0x0ABE8E */
                            push_long(m, r, 0x000ABE9Cu); /* 0x0ABE98 bsr.w $ac426 */
                            if (pb_0AC426_sub(m, r) < 0) return -1;
                            r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x0Cu)); /* 0x0ABE9C 0x0ABED0 */
                        } else {
                            uint32_t d2 = (uint32_t)b2; /* 0x0ABE96 0x0ABEA0 0x0ABEA2 */
                            if ((uint8_t)d2 < 9u) { /* 0x0ABEA6 */
                                d2 = (d2 & 0xFFFFFF00u) | (uint8_t)(d2 - 1u); /* 0x0ABEAA 0x0ABEB2 */
                            } else {
                                d2 = set_word(d2, (uint16_t)(d2 - 0x18u)); /* 0x0ABEAC 0x0ABEB0 */
                            }
                            r->d[2] = d2;
                            push_long(m, r, 0x000ABEBCu); /* 0x0ABEB6 jsr $ae0e8 */
                            if (pb_0AE0E8_sub(m, r) < 0) return -1;
                            r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x0Cu)); /* 0x0ABEBC 0x0ABED0 */
                        }
                    }

                draw_0abed4:
                    r->d[1] = set_word(r->d[1], rd16(m, a0 + 0x0Eu)); /* 0x0ABED4 */
                    push_long(m, r, 0x000ABEDEu);   /* 0x0ABED8 jsr $adfe2 */
                    if (pb_0ADFE2_sub(m, r) < 0) return -1;
                pop_d03_next:
                    r->d[0] = rd32(m, save_d03 + 0u); /* 0x0ABEDE movem.l (a7)+, d0-d3 */
                    r->d[1] = rd32(m, save_d03 + 4u);
                    r->d[2] = rd32(m, save_d03 + 8u);
                    r->d[3] = rd32(m, save_d03 + 12u);
                    r->a[7] = save_d03 + 16u;
                    skip_to_0abff0 = 1;             /* 0x0ABEE2 bra.w $abff0 */
                    goto after_cell;
                }

            at_0abee6:;
                uint8_t b2 = rd8(m, a0 + 2u);
                if (b2 == 0u) {                     /* 0x0ABEE6 */
                    do_0abf7a = 1;                  /* 0x0ABEEC */
                } else if (b2 == 0xFFu) {           /* 0x0ABEF0 */
                    do_0abf7a = 1;                  /* 0x0ABEF6 */
                } else if (b2 == 0x20u) {           /* 0x0ABEFA */
                    do_0abf7a = 1;                  /* 0x0ABF00 */
                } else if (rd16(m, 0x0041F772u) < 6u) { /* 0x0ABF04 */
                    do_0abfa2 = 1;                  /* 0x0ABF0C */
                } else if ((rd8(m, 0x0041F838u) & 0x01u) != 0u) { /* 0x0ABF10 */
                    do_0abfa2 = 1;                  /* 0x0ABF18 */
                } else {
                    uint16_t fba = rd16(m, 0x0041F7BAu); /* 0x0ABF1C */
                    r->d[3] = set_word(r->d[3], fba);
                    if ((uint8_t)fba >= rd8(m, a0 + 3u)) { /* 0x0ABF22 0x0ABF26 */
                        if (b2 < 9u) {              /* 0x0ABF2A 0x0ABF30 */
                            wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x20u)); /* 0x0ABF34 */
                            push_long(m, r, 0x000ABF3Eu); /* 0x0ABF38 jsr $b1f0a */
                            if (Pb_0B1F0A(m, r) < 0) return -1;
                            do_0abf7a = 1;          /* 0x0ABF3E bra.w $abf7a */
                        } else {
                            uint16_t f6e = rd16(m, 0x0041F76Eu);
                            if (f6e == 0u) {        /* 0x0ABF42 */
                                goto do_0abf70;     /* 0x0ABF4A */
                            } else if (f6e == 1u) { /* 0x0ABF4C */
                                goto do_0abf70;     /* 0x0ABF54 */
                            } else if (rd8(m, a0 + 5u) != 0u) { /* 0x0ABF56 */
                                goto do_0abf70;     /* 0x0ABF5A */
                            } else {
                                wr8(m, a0 + 0u, 0u); /* 0x0ABF5E */
                                wr8(m, a0 + 1u, 0u); /* 0x0ABF60 */
                                wr8(m, a0 + 6u, 0u); /* 0x0ABF64 */
                                wr8(m, a0 + 7u, 0u); /* 0x0ABF68 */
                                skip_to_0abff0 = 1; /* 0x0ABF6C bra.w $abff0 */
                            }
                            if (!skip_to_0abff0) {
                            do_0abf70:
                                wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x10u)); /* 0x0ABF70 */
                                push_long(m, r, 0x000ABF7Au); /* 0x0ABF74 jsr $b2010 */
                                if (Pb_0B2010(m, r) < 0) return -1;
                                do_0abf7a = 1;
                            }
                        }
                    } else {
                        do_0abfa2 = 1;
                    }
                }
            }

        after_cell:
            if (!skip_to_0abff0) {
                if (do_0abf7a) {
                    uint16_t f6e = rd16(m, 0x0041F76Eu);
                    int check_d0 = 0;
                    if (f6e == 0u) {                /* 0x0ABF7A */
                        check_d0 = 1;               /* 0x0ABF82 */
                    } else if (f6e == 1u) {         /* 0x0ABF84 */
                        check_d0 = 1;               /* 0x0ABF8C */
                    } else if (rd8(m, a0 + 5u) != 0u) { /* 0x0ABF8E */
                        check_d0 = 1;
                    } else {
                        skip_to_0abff0 = 1;         /* 0x0ABF92 */
                    }
                    if (check_d0) {
                        if ((r->d[0] & 0xFFFFu) != 0u) { /* 0x0ABF94 */
                            push_long(m, r, 0x000ABF9Cu); /* 0x0ABF98 bsr.w $ac014 */
                            if (Pb_0AC014(m, r) < 0) return -1;
                            r->d[0] &= 0xFFFF0000u; /* 0x0ABF9C clr.w d0 */
                            skip_to_0abff0 = 1;     /* 0x0ABF9E */
                        } else {
                            skip_to_0abff0 = 1;     /* 0x0ABF96 */
                        }
                    }
                } else if (do_0abfa2) {
                    uint16_t f6e = rd16(m, 0x0041F76Eu);
                    int draw_cell = 0;
                    if (f6e == 0u) {                /* 0x0ABFA2 */
                        draw_cell = 1;              /* 0x0ABFAA */
                    } else if (f6e == 1u) {         /* 0x0ABFAC */
                        draw_cell = 1;              /* 0x0ABFB4 */
                    } else if (rd8(m, a0 + 5u) != 0u) { /* 0x0ABFB6 */
                        draw_cell = 1;
                    } else {
                        skip_to_0abff0 = 1;         /* 0x0ABFBA */
                    }
                    if (draw_cell) {
                        if ((r->d[0] & 0xFFFFu) == 0u) { /* 0x0ABFBC */
                            r->d[1] = set_word(r->d[1], rd16(m, a0 + 0x0Cu)); /* 0x0ABFC0 */
                            r->d[2] = set_word(r->d[2], rd16(m, a0 + 0x0Eu)); /* 0x0ABFC4 */
                        } else {
                            int d0_nz = 1;          /* 0x0ABFBE bne.b $abfc8 */
                            (void)d0_nz;
                        }
                        r->a[7] -= 8u;              /* 0x0ABFC8 movem.l d1-d2, -(a7) */
                        wr32(m, r->a[7] + 0u, r->d[1]);
                        wr32(m, r->a[7] + 4u, r->d[2]);
                        push_long(m, r, 0x000ABFD0u); /* 0x0ABFCC bsr.w $ac20c */
                        if (Pb_0AC20C(m, r) < 0) return -1;

                        push_long(m, r, r->a[0]);   /* 0x0ABFD0 movem.l a0, -(a7) */
                        r->a[0] = r->a[1];          /* 0x0ABFD4 movea.l a1, a0 */
                        push_long(m, r, r->d[0]);   /* 0x0ABFD6 movem.l d0, -(a7) */
                        push_long(m, r, 0x000ABFE0u); /* 0x0ABFDA jsr $2c7e.l */
                        if (Pb_002C7E(m, r) < 0) return -1;
                        r->d[0] = rd32(m, r->a[7]); /* 0x0ABFE0 movem.l (a7)+, d0 */
                        r->a[7] += 4u;
                        r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 1u)); /* 0x0ABFE4 */
                        r->a[0] = rd32(m, r->a[7]); /* 0x0ABFE8 movem.l (a7)+, a0 */
                        r->a[7] += 4u;
                        r->d[1] = rd32(m, r->a[7] + 0u); /* 0x0ABFEC movem.l (a7)+, d1-d2 */
                        r->d[2] = rd32(m, r->a[7] + 4u);
                        r->a[7] += 8u;
                    }
                }
            }

            r->d[3] = rd32(m, r->a[7] + 0u);        /* 0x0ABFF0 movem.l (a7)+, d3/a0 */
            r->a[0] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            r->a[0] += 0x10u;                       /* 0x0ABFF4 adda.l #$10, a0 */
            uint16_t c3 = (uint16_t)(r->d[3] & 0xFFFFu);
            r->d[3] = set_word(r->d[3], (uint16_t)(c3 - 1u));
            if (c3 == 0u) break;                    /* 0x0ABFFA dbra d3, $abde2 */
        }

        if ((r->d[0] & 0xFFFFu) != 0u) {            /* 0x0ABFFE */
            push_long(m, r, 0x000AC006u);           /* 0x0AC002 bsr.w $ac014 */
            if (Pb_0AC014(m, r) < 0) return -1;
        }
        r->d[2] = rd32(m, r->a[7]);                 /* 0x0AC006 movem.l (a7)+, d2 */
        r->a[7] += 4u;
        uint16_t c2 = (uint16_t)(r->d[2] & 0xFFFFu);
        r->d[2] = set_word(r->d[2], (uint16_t)(c2 - 1u));
        if (c2 == 0u) break;                        /* 0x0AC00A dbra d2, $abdc4 */
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0AC00E movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                  /* 0x0AC012 rts */
    return 0;
}
