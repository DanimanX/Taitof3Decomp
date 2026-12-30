/* partial 0x0AE492: update character voice/SFX and draw character animation frame and sub-effects for object A0 with palette/sprite index D2.w. */
#include "pb_auto.h"

static int call_0AE004(const f3mem_t *m, f3regs_t *r, uint32_t ret_addr)
{
    push_long(m, r, ret_addr);                      /* bsr.w $ae004 */
    push_long(m, r, 0x000AE008u);                   /* 0x0AE004 bsr.w $adf38 */
    if (Pb_0ADF38(m, r) < 0) {
        return -1;
    }
    return Pb_0AE008(m, r);                         /* 0x0AE008..0x0AE034 rts */
}

/* ROM 0x0AF15E: compute character base sprite coords (D0.w, D1.w), palette/tile (D2.w), and flip (D3.b) from character table 0x0AF594. */
static int pb_0AF15E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t ch = rd8(m, a0 + 0x3Fu);                /* 0x0AF15E..0x0AF160 */
    uint32_t a2 = rd32(m, 0x000AF594u + (uint32_t)(int32_t)(int16_t)(uint16_t)ch * 4u); /* 0x0AF164 */
    uint16_t d0w, d1w, d2w;
    uint8_t d3b;

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {      /* 0x0AF16C..0x0AF174 */
        d3b = 1u;                                   /* 0x0AF178 move.b #$1, d3 */
        d2w = rd16(m, a2 + 4u);                     /* 0x0AF17C */
        d1w = rd16(m, a2 + 8u);                     /* 0x0AF180 */
        d0w = rd16(m, a2 + 0xAu);                   /* 0x0AF184 */
        if (rd16(m, 0x0041F76Eu) == 1u) {           /* 0x0AF188..0x0AF190 */
            d0w = (uint16_t)(d0w + 0x48u);          /* 0x0AF194 */
        }
    } else {
        /* 0x0AF19A..0x0AF202 (no capture reaches it yet, not counted) */
        d3b = 0u;                                   /* 0x0AF19A clr.b d3 */
        d2w = rd16(m, a2 + 6u);                     /* 0x0AF19C */
        if (rd8(m, 0x0040AFE5u) == 2u) {            /* 0x0AF1A0..0x0AF1A8 */
            if (rd8(m, 0x0040796Au) == 0u) {        /* 0x0AF1AA..0x0AF1B0 */
                d2w = rd16(m, a2 + 4u);             /* 0x0AF1E6 */
            }
        } else if (rd16(m, 0x0041F76Cu) == 3u) {    /* 0x0AF1B2..0x0AF1BA */
            uint16_t st = rd16(m, 0x0041F772u);
            if (st == 0x1Au || st == 0x0Au) {       /* 0x0AF1BC..0x0AF1CE */
                if (rd8(m, 0x0041F87Cu) == 1u) {    /* 0x0AF1D0..0x0AF1D8 */
                    d2w = rd16(m, a2 + 4u);         /* 0x0AF1E6 */
                }
            } else if (rd8(m, 0x0041F85Eu) == 1u) { /* 0x0AF1DC..0x0AF1E4 */
                d2w = rd16(m, a2 + 4u);             /* 0x0AF1E6 */
            }
        }
        d1w = rd16(m, a2 + 8u);                     /* 0x0AF1EA */
        d0w = rd16(m, a2 + 0xCu);                   /* 0x0AF1EE */
        if (rd16(m, 0x0041F76Eu) == 1u) {           /* 0x0AF1F2..0x0AF1FA */
            d0w = (uint16_t)(d0w + 0x48u);          /* 0x0AF1FE */
        }
    }

    if (ch == 8u) {                                 /* 0x0AF202..0x0AF236 (no capture reaches it yet, not counted) */
        uint8_t s56 = rd8(m, a0 + 0x56u);
        uint8_t c6 = rd8(m, a0 + 6u);
        if ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) {
            if (s56 == 0x0Au && c6 >= 0x15u) {      /* 0x0AF222..0x0AF2BC */
                d2w = 0x014Au;                      /* 0x0AF2AC */
            }
        } else {
            if (s56 == 9u) {                        /* 0x0AF23A..0x0AF2A2 */
                if (c6 >= 0x15u) {
                    d0w = (uint16_t)(d0w + 0x20u);  /* 0x0AF2BE */
                }
            } else if (s56 == 0x0Au) {              /* 0x0AF242..0x0AF2B0 */
                if (c6 < 0x15u) {
                    d0w = (uint16_t)(d0w + 0x20u);  /* 0x0AF2BE */
                } else {
                    d2w = 0x014Au;                  /* 0x0AF2AC */
                }
            } else if (s56 == 3u) {                 /* 0x0AF24A..0x0AF28E */
                if (c6 == 5u) {
                    d0w = (uint16_t)(d0w + 0x20u);
                }
            } else if (s56 == 4u) {                 /* 0x0AF252..0x0AF298 */
                if (c6 == 0x0Cu) {
                    d0w = (uint16_t)(d0w + 0x20u);
                }
            } else if (s56 == 5u) {                 /* 0x0AF25A..0x0AF284 */
                if (c6 == 4u || c6 == 9u) {
                    d0w = (uint16_t)(d0w + 0x20u);
                }
            } else if (s56 == 8u) {                 /* 0x0AF262..0x0AF272 */
                if (c6 >= 2u) {
                    d0w = (uint16_t)(d0w + 0x20u);
                }
            }
        }
    }

    r->d[0] = (uint32_t)d0w;
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = (uint32_t)d3b;
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x0AF2C2 rts */
    return 0;
}

/* partial 0x0AF6D4: draw extra animated overlay sprite for character 5 using tables 0x0AF83A and 0x0AF90C (capture only hits ch!=5 early exit). */
static int pb_0AF6D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t save_d2;

    push_long(m, r, r->d[2]);                       /* 0x0AF6D4 movem.l d2, -(a7) */
    save_d2 = r->a[7];

    if (rd8(m, a0 + 0x3Fu) == 5u) {                 /* 0x0AF6D8..0x0AF6DE (no capture reaches it yet, not counted) */
        uint8_t c5 = (uint8_t)(rd8(m, a0 + 0xC5u) + 1u); /* 0x0AF6E2 */
        uint8_t s56;
        uint32_t a1, a2;
        uint16_t cnt_max, c4, d0w, d1w, d2w, d4w, d5w;
        uint8_t d3b;

        wr8(m, a0 + 0xC5u, c5);
        if (c5 >= 3u) {                             /* 0x0AF6E8..0x0AF6EE */
            wr8(m, a0 + 0xC5u, 0u);                 /* 0x0AF6F0 */
            wr8(m, a0 + 0xC4u, (uint8_t)(rd8(m, a0 + 0xC4u) + 1u)); /* 0x0AF6F4 */
        }

        s56 = rd8(m, a0 + 0x56u);                   /* 0x0AF6FC */
        a1 = rd32(m, 0x000AF83Au + (uint32_t)(int32_t)(int16_t)(uint16_t)s56 * 4u); /* 0x0AF700 */
        cnt_max = rd16(m, a1);                      /* 0x0AF708 move.w (a1), d1 */
        a1 += 4u;                                   /* 0x0AF70A adda.l #$4, a1 */
        c4 = rd8(m, a0 + 0xC4u);                    /* 0x0AF712 */
        if (c4 >= cnt_max) {                        /* 0x0AF716..0x0AF71E */
            wr8(m, a0 + 0xC4u, 0u);
            c4 = 0u;
        }
        a1 = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)c4 * 4u); /* 0x0AF720 */
        d0w = rd16(m, a0 + 0xC0u);                  /* 0x0AF724 */
        d1w = rd16(m, a0 + 0xC2u);                  /* 0x0AF728 */
        a2 = rd32(m, 0x000AF90Cu + (uint32_t)(int32_t)(int16_t)(uint16_t)s56 * 4u); /* 0x0AF72C..0x0AF732 */

        if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {  /* 0x0AF73A..0x0AF742 */
            d3b = 1u;                               /* 0x0AF744 */
            d0w = (uint16_t)(d0w + rd16(m, a2));    /* 0x0AF748 */
        } else {
            d3b = 0u;                               /* 0x0AF74C */
            d0w = (uint16_t)(d0w + rd16(m, a2 + 2u)); /* 0x0AF74E */
        }
        a2 += 4u;                                   /* 0x0AF752 */
        d1w = (uint16_t)(d1w + rd16(m, a2));        /* 0x0AF758 */
        a2 += 2u;

        if ((s56 == 5u && rd8(m, a0 + 0x58u) == 0u) ||
            (s56 >= 2u && s56 < 7u && rd8(m, a0 + 0x58u) >= 0x0Fu && rd8(m, a0 + 0x58u) < 0x1Fu)) {
            if ((rd8(m, 0x0041F841u) & 0x10u) != 0u) { /* 0x0AF78C..0x0AF794 */
                d0w = (uint16_t)(d0w + 8u);         /* 0x0AF796 */
            }
        }

        if (s56 == 9u && rd8(m, a0 + 0x58u) >= 4u && rd8(m, a0 + 0xC6u) >= 8u) { /* 0x0AF79A..0x0AF7B2 */
            uint8_t c7;
            d5w = rd16(m, a2);                      /* 0x0AF7B6 */
            a2 += 2u;
            d4w = rd8(m, a0 + 0xC6u);               /* 0x0AF7B8..0x0AF7BA */
            d0w = (uint16_t)(d0w + rd16(m, a2 + (uint32_t)(int32_t)(int16_t)d4w * 4u)); /* 0x0AF7BE */
            d1w = (uint16_t)(d1w + rd16(m, a2 + (uint32_t)(int32_t)(int16_t)d4w * 4u + 2u)); /* 0x0AF7C2 */
            c7 = rd8(m, a0 + 0xC7u);                /* 0x0AF7C6 */
            if (c7 >= 0x30u) {                      /* 0x0AF7CC bcc.b $af834 */
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
                r->d[4] = set_word(r->d[4], d4w);
                r->d[5] = set_word(r->d[5], d5w);
                r->a[1] = a1;
                r->a[2] = a2;
                r->d[2] = rd32(m, save_d2);
                r->a[7] += 4u;
                r->a[7] += 4u;
                return 0;
            }
            d5w = (uint16_t)(rd16(m, 0x0041F84Cu) & 3u); /* 0x0AF7CE..0x0AF7D8 */
            if (d5w == 0u) {
                c7 = (uint8_t)(c7 + 1u);            /* 0x0AF7DA */
                wr8(m, a0 + 0xC7u, c7);
            }
            d5w = c7;                               /* 0x0AF7E0..0x0AF7E2 */
            if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) { /* 0x0AF7E6 */
                d0w = (uint16_t)(d0w + d5w);        /* 0x0AF7F0 */
            } else {
                d0w = (uint16_t)(d0w - d5w);        /* 0x0AF7F6 */
            }
            r->d[4] = set_word(r->d[4], d4w);
        } else {
            d5w = rd16(m, a2);                      /* 0x0AF7FC move.w (a2)+, d5 */
            a2 += 2u;
            if (d5w != 0u) {                        /* 0x0AF7FE beq.w $af824 */
                d4w = rd8(m, a0 + 0xC6u);           /* 0x0AF802..0x0AF804 */
        r->d[4] = (uint32_t)d4w;
                if (d4w >= d5w) {                   /* 0x0AF808..0x0AF810 */
                    wr8(m, a0 + 0xC6u, 0u);
                    d4w = 0u;
                }
                wr8(m, a0 + 0xC7u, 0u);             /* 0x0AF812 */
                wr8(m, a0 + 0xC6u, (uint8_t)(d4w + 1u)); /* 0x0AF816 */
                d0w = (uint16_t)(d0w + rd16(m, a2 + (uint32_t)(int32_t)(int16_t)d4w * 4u)); /* 0x0AF81C */
                d1w = (uint16_t)(d1w + rd16(m, a2 + (uint32_t)(int32_t)(int16_t)d4w * 4u + 2u)); /* 0x0AF820 */
                r->d[4] = set_word(r->d[4], d4w);
            }
        }

        d2w = 0x0149u;                              /* 0x0AF824 move.w #$149, d2 */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
        r->d[5] = set_word(r->d[5], d5w);
        r->a[1] = a1;
        r->a[2] = a2;
        {
            uint32_t sp_d03 = r->a[7] - 16u;        /* 0x0AF828 movem.l d0-d3, -(a7) */
            r->a[7] = sp_d03;
            wr32(m, sp_d03 + 0u, r->d[0]);
            wr32(m, sp_d03 + 4u, r->d[1]);
            wr32(m, sp_d03 + 8u, r->d[2]);
            wr32(m, sp_d03 + 12u, r->d[3]);
            if (call_0AE004(m, r, 0x000AF830u) < 0) { /* 0x0AF82C bsr.w $ae004 */
                return -1;
            }
            r->d[0] = rd32(m, sp_d03 + 0u);         /* 0x0AF830 movem.l (a7)+, d0-d3 */
            r->d[1] = rd32(m, sp_d03 + 4u);
            r->d[2] = rd32(m, sp_d03 + 8u);
            r->d[3] = rd32(m, sp_d03 + 12u);
            r->a[7] = sp_d03 + 16u;
        }
    }

    r->d[2] = rd32(m, save_d2);                     /* 0x0AF834 movem.l (a7)+, d2 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0AF838 rts */
    return 0;
}

static int advance_anim_seq(const f3mem_t *m, f3regs_t *r, uint32_t a0,
                            uint32_t *a1_io, uint32_t shift, uint8_t mode_tag,
                            uint32_t *entry_out)
{
    uint32_t base_a1 = *a1_io;
    uint32_t save_a1;

    for (;;) {
        uint16_t d1w;
        uint32_t p;
        uint8_t b;

        push_long(m, r, base_a1);                   /* movem.l a1, -(a7) */
        save_a1 = r->a[7];
        d1w = rd8(m, a0 + 6u);
        p = base_a1 + ((uint32_t)d1w << shift);
        b = rd8(m, p);

        if (b == 0xFFu) {
            wr8(m, a0, rd8(m, a0) | 0x04u);
            wr8(m, a0 + 7u, 0u);
            wr8(m, a0 + 6u, 0u);
            if (mode_tag == 0x80u && rd8(m, a0 + 0x3Fu) == 7u && rd8(m, a0 + 0x56u) == 6u) {
                wr8(m, a0 + 6u, 5u);                /* 0x0AE706 */
            } else if (mode_tag == 0xF0u && rd8(m, a0 + 0x3Fu) == 4u && rd8(m, a0 + 0x56u) == 6u) {
                wr8(m, a0 + 6u, 0x13u);             /* 0x0AEF4A */
            }
            base_a1 = rd32(m, save_a1);
            r->a[7] += 4u;
            d1w = rd8(m, a0 + 6u);
            r->d[1] = (uint32_t)((uint16_t)(d1w << shift));
            *entry_out = base_a1 + r->d[1];
            *a1_io = base_a1;
            return 0;
        } else if (b == 0xFEu) {                    /* (no capture reaches it yet, not counted) */
            wr8(m, a0, rd8(m, a0) | 0x04u);
            r->d[1] = (uint32_t)d1w;
            return 1;
        } else if (b == 0xFDu) {                    /* (no capture reaches it yet, not counted) */
            base_a1 = rd32(m, save_a1);
            r->a[7] += 4u;
            d1w = (uint16_t)(rd8(m, a0 + 6u) - 1u);
            wr8(m, a0, rd8(m, a0) | 0x04u);
            r->d[1] = (uint32_t)(uint16_t)(d1w << shift);
            *entry_out = base_a1 + (uint32_t)(int32_t)(int16_t)(d1w << shift);
            *a1_io = base_a1;
            return 2;
        } else if (b >= 0x80u) {
            wr8(m, a0, rd8(m, a0) | 0x04u);
            wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) - (b & 0x0Fu)));
            base_a1 = rd32(m, save_a1);
            r->a[7] += 4u;
        } else {
            uint8_t dur = rd8(m, p + 1u);
            uint8_t cur7 = rd8(m, a0 + 7u);
            if (dur <= cur7) {
                uint8_t next6 = (uint8_t)(rd8(m, a0 + 6u) + 1u);
                wr8(m, a0 + 7u, 0u);
                wr8(m, a0 + 6u, next6);
                if (mode_tag == 0xE0u &&
                    rd8(m, a0 + 0x3Fu) == 5u &&
                    (rd8(m, 0x0041F841u) & 0x01u) == 0u &&
                    next6 < 2u &&
                    rd8(m, a0 + 0x56u) >= 2u &&
                    rd8(m, a0 + 0x56u) < 5u) {     /* 0x0AED6C..0x0AEDB4 */
                    wr8(m, 0x0041F86Bu, (uint8_t)(rd8(m, a0 + 0x56u) - 2u));
                    wr8(m, 0x0041F841u, rd8(m, 0x0041F841u) | 0x01u);
                    wr8(m, a0 + 0xC8u, 0u);
                    wr8(m, a0 + 0xC9u, 0u);
                    wr8(m, a0 + 0xCAu, 0u);
                }
                base_a1 = rd32(m, save_a1);
                r->a[7] += 4u;
            } else {
                wr8(m, a0 + 7u, (uint8_t)(cur7 + 1u));
                base_a1 = rd32(m, save_a1);
                r->a[7] += 4u;
                d1w = rd8(m, a0 + 6u);
                r->d[1] = (uint32_t)((uint16_t)(d1w << shift));
                *entry_out = base_a1 + r->d[1];
                *a1_io = base_a1;
                return 0;
            }
        }
    }
}

/* 0x0AE736..0x0AF15A multipart modes 0x90/0xB0/0xD0/0xF0 (no capture reaches it yet, not counted) */
static int draw_multipart_loop(const f3mem_t *m, f3regs_t *r, uint32_t a0,
                               uint32_t a2, uint16_t d4w, int flip_xor_mode,
                               int char46_mode)
{
    uint16_t d5w = 0u;
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];
    uint8_t d3b = (uint8_t)r->d[3];
    uint32_t a1 = r->a[1];

    if (char46_mode &&
        rd8(m, a0 + 0x3Fu) == 4u &&
        rd8(m, a0 + 0x56u) == 6u &&
        rd8(m, a0 + 6u) >= 0x13u) {                 /* 0x0AF012..0x0AF08E */
        wr16(m, 0x0041F7D4u, 0x0138u);
        d2w = 0x013Bu;
        if ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) {
            int alt = 1;
            if (rd16(m, 0x0041F76Cu) == 3u) {
                uint16_t st = rd16(m, 0x0041F772u);
                if (st == 0x1Au || st == 0x0Au) {
                    if (rd8(m, 0x0041F87Cu) == 1u) alt = 0;
                } else {
                    alt = 0;
                }
            } else if (rd8(m, 0x0040AFE5u) == 2u) {
                if (rd8(m, 0x0040796Au) == 0u) alt = 0;
            } else if (rd8(m, 0x0041F85Eu) == 1u) {
                alt = 0;
            }
            if (alt) {
                wr16(m, 0x0041F7D4u, 0x0139u);
                d2w = 0x013Cu;
            }
        }
    }

    for (;;) {
        uint32_t sp_save = r->a[7] - 24u;           /* movem.l d0-d4/a2, -(a7) */

        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
        r->d[4] = set_word(r->d[4], d4w);
        r->d[5] = set_word(r->d[5], d5w);
        r->a[1] = a1;
        r->a[2] = a2;

        r->a[7] = sp_save;
        wr32(m, sp_save + 0u, r->d[0]);
        wr32(m, sp_save + 4u, r->d[1]);
        wr32(m, sp_save + 8u, r->d[2]);
        wr32(m, sp_save + 12u, r->d[3]);
        wr32(m, sp_save + 16u, r->d[4]);
        wr32(m, sp_save + 20u, a2);

        if ((uint8_t)d5w >= 2u) {
            r->d[3] &= 0xFFFFFF00u;
        } else if (flip_xor_mode) {
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | (((uint8_t)r->d[3] ^ (uint8_t)d5w) & 1u);
        } else {
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | (((uint8_t)r->d[3] + (uint8_t)d5w) & 1u);
        }

        if (call_0AE004(m, r, flip_xor_mode ? 0x000AF0AAu : 0x000AE81Eu) < 0) {
            return -1;
        }

        r->d[0] = rd32(m, sp_save + 0u);
        r->d[1] = rd32(m, sp_save + 4u);
        r->d[2] = rd32(m, sp_save + 8u);
        r->d[3] = rd32(m, sp_save + 12u);
        r->d[4] = rd32(m, sp_save + 16u);
        a2 = rd32(m, sp_save + 20u);
        r->a[7] = sp_save + 24u;
        d0w = (uint16_t)r->d[0];
        d1w = (uint16_t)r->d[1];
        d2w = (uint16_t)r->d[2];
        d3b = (uint8_t)r->d[3];

        if (d4w == 0u) {
            break;
        }
        d4w = (uint16_t)(d4w - 1u);

        if (char46_mode &&
            rd8(m, a0 + 0x3Fu) == 6u &&
            rd8(m, a0 + 0x56u) == 9u &&
            (rd8(m, 0x0041F83Eu) & 0x80u) != 0u) { /* 0x0AF0B8..0x0AF122 */
            int use_133 = 0;
            if (rd16(m, 0x0041F76Cu) == 3u) {
                uint16_t st = rd16(m, 0x0041F772u);
                if (st == 0x1Au || st == 0x0Au) {
                    use_133 = (rd8(m, 0x0041F87Cu) == 1u);
                } else {
                    use_133 = 1;
                }
            } else if (rd8(m, 0x0040AFE5u) == 2u) {
                use_133 = (rd8(m, 0x0040796Au) == 0u);
            } else if (rd8(m, 0x0041F85Eu) == 1u) {
                use_133 = 1;
            }
            d2w = use_133 ? 0x0133u : 0x0135u;
        }

        if (rd16(m, 0x0041F7D4u) != 0u) {
            d2w = rd16(m, 0x0041F7D4u);
        }

        if (d3b != 0u) {
            a2 += 2u;
            d0w = (uint16_t)(d0w + rd16(m, a2));
            a2 += 2u;
        } else {
            d0w = (uint16_t)(d0w + rd16(m, a2));
            a2 += 4u;
        }
        d1w = (uint16_t)(d1w + rd16(m, a2));
        a2 += 2u;
        d5w = rd16(m, a2);
        a2 += 2u;

        if (char46_mode && d5w >= 0x10u) {           /* 0x0AF148..0x0AF156 */
            wr16(m, 0x0041F7D4u, d5w);
            d2w = d5w;
            d5w = 0u;
        }
        a1 = rd32(m, a2);
        a2 += 4u;
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
    r->d[4] = set_word(r->d[4], d4w);
    r->d[5] = set_word(r->d[5], d5w);
    r->a[1] = a1;
    r->a[2] = a2;
    return 0;
}

int Pb_0AE492(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t save_d01;
    uint16_t d2w;
    uint32_t a1, a2;
    uint8_t d0b, d1b;

    r->a[7] -= 16u;                                 /* 0x0AE492 movem.l d0-d2/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    push_long(m, r, 0x000AE49Au);                   /* 0x0AE496 bsr.w $ae15c */
    if (Pb_0AE15C(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AE49A movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    a0 = rd32(m, r->a[7] + 12u);
    r->a[0] = a0;
    r->a[7] += 16u;

    r->a[7] -= 8u;                                  /* 0x0AE49E movem.l d0-d1, -(a7) */
    save_d01 = r->a[7];
    wr32(m, save_d01 + 0u, r->d[0]);
    wr32(m, save_d01 + 4u, r->d[1]);

    d2w = (uint16_t)r->d[2];
    for (;;) {                                      /* 0x0AE4A2..0x0AE4D0 */
        uint8_t idx;
        wr8(m, a0, rd8(m, a0) & ~0x04u);            /* 0x0AE4A2 bclr.b #$2, (a0) */
        idx = rd8(m, a0 + 0x3Fu);                   /* 0x0AE4A8 */
        a2 = rd32(m, 0x000AF594u + (uint32_t)idx * 4u); /* 0x0AE4AC */
        a2 = rd32(m, a2);                           /* 0x0AE4B4 */
        r->d[3] = (uint32_t)rd8(m, a2 + (uint32_t)(int32_t)(int16_t)d2w); /* 0x0AE4B6..0x0AE4B8 */
        if (r->d[3] != 0xFFu) {                     /* 0x0AE4BC..0x0AE4C0 */
            break;
        }
        wr8(m, a0 + 0x56u, 0u);                     /* 0x0AE4C2 */
        d2w = 0u;                                   /* 0x0AE4C6 */
        wr8(m, a0 + 7u, 0u);                        /* 0x0AE4C8 */
        wr8(m, a0 + 6u, 0u);                        /* 0x0AE4CC */
    }

    a1 = rd32(m, 0x000C80DCu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3] * 4u); /* 0x0AE4D2..0x0AE4D8 */
    d2w = rd16(m, a1);                              /* 0x0AE4DC move.w (a1)+, d2 */
    a1 += 2u;
    if (d2w == 0xFFFFu) {                           /* 0x0AE4DE..0x0AE4E2 */
        d2w = (uint16_t)(rd8(m, a0 + 2u) - 1u);     /* 0x0AE4E4..0x0AE4EA */
        r->d[2] = (uint32_t)d2w;
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }

    d0b = rd8(m, a1++);                             /* 0x0AE4EE move.b (a1)+, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->a[1] = a1;
    r->a[2] = a2;

    if (d0b == 0u) {                                /* 0x0AE4F0 beq.w $ae582 */
        d2w = 0xFFFFu;                              /* 0x0AE582 */
        r->d[2] = set_word(r->d[2], d2w);
        goto finish_overlay;
    }

    d1b = rd8(m, a1++);                             /* 0x0AE4F4 move.b (a1)+, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    r->a[1] = a1;

    if (d1b == 0x80u || d1b == 0x90u || d1b == 0xA0u || d1b == 0xB0u ||
        d1b == 0xC0u || d1b == 0xD0u || d1b == 0xE0u || d1b == 0xF0u) {
        uint32_t shift = (d1b <= 0x90u) ? 1u : (d1b <= 0xD0u) ? 2u : 3u;
        int is_multi = (d1b == 0x90u || d1b == 0xB0u || d1b == 0xD0u || d1b == 0xF0u);
        uint32_t entry = 0u;
        int rc;

        if (d1b == 0x80u &&
            rd8(m, a0 + 0x3Fu) == 7u &&
            rd8(m, a0 + 0x56u) >= 2u &&
            rd8(m, a0 + 0x56u) < 5u &&
            rd8(m, a0 + 6u) >= 7u) {                /* 0x0AE590..0x0AE658 (no capture reaches it yet, not counted) */
            uint32_t sp_ext = r->a[7] - 20u;
            uint32_t ca = rd32(m, 0x000AF594u + 7u * 4u);
            uint16_t ex_d1 = (uint16_t)(rd16(m, ca + 8u) - 0x0010u);
            uint16_t ex_d0 = (uint16_t)(((rd8(m, 0x0041F83Eu) & 0x80u) ? rd16(m, ca + 0xCu) : rd16(m, ca + 0xAu)) - 0x0018u);
            uint32_t ex_a1 = ((rd8(m, a0 + 6u) & 1u) != 0u) ? 0x0002082Cu : 0x00020852u;
            uint32_t sp_sub;

            if (rd16(m, 0x0041F76Eu) == 1u) {
                ex_d0 = (uint16_t)(ex_d0 + 0x0048u);
            }
            r->a[7] = sp_ext;
            wr32(m, sp_ext + 0u, r->d[0]);
            wr32(m, sp_ext + 4u, r->d[1]);
            wr32(m, sp_ext + 8u, r->d[2]);
            wr32(m, sp_ext + 12u, r->d[3]);
            wr32(m, sp_ext + 16u, a1);

            r->d[0] = set_word(r->d[0], ex_d0);
            r->d[1] = set_word(r->d[1], ex_d1);
            r->d[2] = set_word(r->d[2], 0x0142u);
            r->d[3] = r->d[3] & 0xFFFFFF00u;
            r->a[1] = ex_a1;

            sp_sub = r->a[7] - 12u;
            r->a[7] = sp_sub;
            wr32(m, sp_sub + 0u, r->d[0]);
            wr32(m, sp_sub + 4u, r->d[1]);
            wr32(m, sp_sub + 8u, r->d[2]);
            if (call_0AE004(m, r, 0x000AE61Cu) < 0) return -1;
            r->d[0] = rd32(m, sp_sub + 0u);
            r->d[1] = rd32(m, sp_sub + 4u);
            r->d[2] = rd32(m, sp_sub + 8u);
            r->a[7] = sp_sub + 12u;

            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x30u));
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | 1u;
            sp_sub = r->a[7] - 12u;
            r->a[7] = sp_sub;
            wr32(m, sp_sub + 0u, r->d[0]);
            wr32(m, sp_sub + 4u, r->d[1]);
            wr32(m, sp_sub + 8u, r->d[2]);
            if (call_0AE004(m, r, 0x000AE630u) < 0) return -1;
            r->d[0] = rd32(m, sp_sub + 0u);
            r->d[1] = rd32(m, sp_sub + 4u);
            r->d[2] = rd32(m, sp_sub + 8u);
            r->a[7] = sp_sub + 12u;

            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x30u));
            r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 0x30u));
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | 2u;
            sp_sub = r->a[7] - 12u;
            r->a[7] = sp_sub;
            wr32(m, sp_sub + 0u, r->d[0]);
            wr32(m, sp_sub + 4u, r->d[1]);
            wr32(m, sp_sub + 8u, r->d[2]);
            if (call_0AE004(m, r, 0x000AE648u) < 0) return -1;
            r->d[0] = rd32(m, sp_sub + 0u);
            r->d[1] = rd32(m, sp_sub + 4u);
            r->d[2] = rd32(m, sp_sub + 8u);
            r->a[7] = sp_sub + 12u;

            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x30u));
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | 3u;
            if (call_0AE004(m, r, 0x000AE658u) < 0) return -1;

            r->d[0] = rd32(m, sp_ext + 0u);
            r->d[1] = rd32(m, sp_ext + 4u);
            r->d[2] = rd32(m, sp_ext + 8u);
            r->d[3] = rd32(m, sp_ext + 12u);
            a1 = rd32(m, sp_ext + 16u);
            r->a[7] = sp_ext + 20u;
        }

        if (d1b == 0xC0u) {                         /* 0x0AEAA2 bsr.w $af2c4 (no capture reaches it yet, not counted) */
            push_long(m, r, 0x000AEAA6u);
            if (Pb_0AF2C4(m, r) < 0) {
                return -1;
            }
        }

        a2 = rd32(m, a1);                           /* movea.l (a1)+, a2 */
        a1 += 4u;
        r->a[1] = a1;
        r->a[2] = a2;

        rc = advance_anim_seq(m, r, a0, &a1, shift, d1b, &entry);
        if (rc == 1) {
            r->d[2] = set_word(r->d[2], 0xFFFFu);
            goto finish_overlay;
        }

        if (d1b == 0xA0u || d1b == 0xB0u) {         /* (no capture reaches it yet, not counted) */
            wr16(m, 0x0041F7CAu, (uint16_t)(int16_t)(int8_t)rd8(m, entry + 2u));
            wr16(m, 0x0041F7CCu, (uint16_t)(int16_t)(int8_t)rd8(m, entry + 3u));
        } else if (d1b == 0xC0u || d1b == 0xD0u) {
            uint8_t fl = 0u;
            if (rd8(m, entry + 2u) != 0u) fl = (uint8_t)(fl + 1u);
            if (rd8(m, entry + 3u) != 0u) fl = (uint8_t)(fl + 2u);
            wr8(m, 0x0041F7CEu, fl);
        } else if (d1b == 0xE0u || d1b == 0xF0u) {
            uint8_t fl = 0u;
            wr16(m, 0x0041F7CAu, (uint16_t)(int16_t)(int8_t)rd8(m, entry + 2u));
            wr16(m, 0x0041F7CCu, (uint16_t)(int16_t)(int8_t)rd8(m, entry + 3u));
            if (rd8(m, entry + 4u) != 0u) fl = (uint8_t)(fl + 1u);
            if (rd8(m, entry + 5u) != 0u) fl = (uint8_t)(fl + 2u);
            wr8(m, 0x0041F7CEu, fl);
            wr16(m, 0x0041F7D0u, (uint16_t)(int16_t)(int8_t)rd8(m, entry + 6u));
            wr16(m, 0x0041F7D2u, (uint16_t)(int16_t)(int8_t)rd8(m, entry + 7u));
        }

        if (!is_multi) {
            uint32_t sp_idx = (uint32_t)rd8(m, entry);
            uint32_t ret_15e = (d1b == 0x80u) ? 0x000AE726u
                             : (d1b == 0xA0u) ? 0x000AE920u
                             : (d1b == 0xC0u) ? 0x000AEB7Cu
                                              : 0x000AEE3Cu;
            uint32_t ret_004 = (d1b == 0x80u) ? 0x000AE732u
                             : (d1b == 0xA0u) ? 0x000AE94Au
                             : (d1b == 0xC0u) ? 0x000AEB90u
                                              : 0x000AEE9Cu;
            r->a[1] = rd32(m, a2 + sp_idx * 4u);
            r->d[0] = sp_idx;
            push_long(m, r, ret_15e);
            if (pb_0AF15E(m, r) < 0) return -1;

            if (d1b == 0xA0u || d1b == 0xE0u) {
                uint16_t dx = rd16(m, 0x0041F7CAu);
                uint16_t dy = rd16(m, 0x0041F7CCu);
                uint16_t nx = (rd8(m, 0x0041F83Eu) & 0x80u) ? (uint16_t)(r->d[0] + dx) : (uint16_t)(r->d[0] - dx);
                uint16_t ny = (uint16_t)(r->d[1] + dy);
                if (d1b == 0xE0u) {
                    uint16_t ox = rd16(m, 0x0041F7D0u);
                    nx = (uint16_t)(nx + ox);
                    ny = (uint16_t)(ny + rd16(m, 0x0041F7D2u));
                    wr8(m, 0x0041F841u, rd8(m, 0x0041F841u) & ~0x10u);
                    if (rd8(m, a0 + 0x3Fu) == 5u && ox == 0xFFF8u) {
                        wr8(m, 0x0041F841u, rd8(m, 0x0041F841u) | 0x10u);
                    }
                    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (((uint8_t)r->d[3] ^ rd8(m, 0x0041F7CEu)) & 0xFFu);
                    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, 0x0041F7CEu);
                }
                r->d[0] = set_word(r->d[0], nx);
                r->d[1] = set_word(r->d[1], ny);
            } else if (d1b == 0xC0u) {
                uint8_t fl = rd8(m, 0x0041F7CEu);
                r->d[4] = (r->d[4] & 0xFFFFFF00u) | fl;
                r->d[3] = (r->d[3] & 0xFFFFFF00u) | (((uint8_t)r->d[3] ^ fl) & 0xFFu);
            }

            wr16(m, a0 + 0xC0u, (uint16_t)r->d[0]);
            wr16(m, a0 + 0xC2u, (uint16_t)r->d[1]);
            if (call_0AE004(m, r, ret_004) < 0) return -1;

            if (d1b == 0xC0u) {
                push_long(m, r, 0x000AEB94u);
                if (Pb_0AF3C8(m, r) < 0) return -1;
            }
        } else {
            uint32_t sp_idx = (uint32_t)rd8(m, entry);
            uint32_t tbl = rd32(m, a2 + sp_idx * 4u);
            uint16_t d4w = rd16(m, tbl);
            uint32_t ret_15e = (d1b == 0x90u) ? 0x000AE7F8u
                             : (d1b == 0xB0u) ? 0x000AEA28u
                             : (d1b == 0xD0u) ? 0x000AEC7Cu
                                              : 0x000AEFCAu;
            wr16(m, 0x0041F7D4u, rd16(m, tbl + 2u));
            a1 = rd32(m, tbl + 4u);
            a2 = tbl + 8u;

            push_long(m, r, a2);
            r->d[0] = sp_idx;
            r->d[4] = set_word(r->d[4], d4w);
            r->a[1] = a1;
            r->a[2] = a2;
            push_long(m, r, ret_15e);
            if (pb_0AF15E(m, r) < 0) return -1;
            a2 = rd32(m, r->a[7]);
            r->a[7] += 4u;

            if (d1b == 0xB0u || d1b == 0xF0u) {
                uint16_t dx = rd16(m, 0x0041F7CAu);
                uint16_t dy = rd16(m, 0x0041F7CCu);
                uint16_t nx = (rd8(m, 0x0041F83Eu) & 0x80u) ? (uint16_t)(r->d[0] + dx) : (uint16_t)(r->d[0] - dx);
                uint16_t ny = (uint16_t)(r->d[1] + dy);
                if (d1b == 0xF0u) {
                    nx = (uint16_t)(nx + rd16(m, 0x0041F7D0u));
                    ny = (uint16_t)(ny + rd16(m, 0x0041F7D2u));
                }
                r->d[0] = set_word(r->d[0], nx);
                r->d[1] = set_word(r->d[1], ny);
            }
            if (d1b == 0xD0u || d1b == 0xF0u) {
                push_long(m, r, r->d[4]);
                r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, 0x0041F7CEu);
                r->d[3] = (r->d[3] & 0xFFFFFF00u) | (((uint8_t)r->d[3] ^ (uint8_t)r->d[4]) & 0xFFu);
                r->d[4] = rd32(m, r->a[7]);
                r->a[7] += 4u;
            }

            wr16(m, a0 + 0xC0u, (uint16_t)r->d[0]);
            wr16(m, a0 + 0xC2u, (uint16_t)r->d[1]);
            if (draw_multipart_loop(m, r, a0, a2, d4w,
                                    (d1b == 0xB0u || d1b == 0xF0u) ? 1 : 0,
                                    (d1b == 0xF0u) ? 1 : 0) < 0) {
                return -1;
            }
        }
    } else {
        /* 0x0AE4F6..0x0AE580 default frame mode (no capture reaches it yet, not counted) */
        if (d1b == 0u || d1b <= rd8(m, a0 + 7u)) {  /* 0x0AE4F6..0x0AE566 */
            uint8_t c6 = (uint8_t)(rd8(m, a0 + 6u) + 1u);
            wr8(m, a0 + 7u, 0u);                    /* 0x0AE548 */
            wr8(m, a0 + 6u, c6);                    /* 0x0AE54C */
            if (c6 >= d0b) {                        /* 0x0AE552..0x0AE558 */
                wr8(m, a0, rd8(m, a0) | 0x04u);     /* 0x0AE55A */
                wr8(m, a0 + 7u, 0u);                /* 0x0AE55E */
                wr8(m, a0 + 6u, 0u);                /* 0x0AE562 */
            }
        } else {
            wr8(m, a0 + 7u, (uint8_t)(rd8(m, a0 + 7u) + 1u)); /* 0x0AE540 */
        }

        r->d[0] = (uint32_t)rd8(m, a0 + 6u);        /* 0x0AE566..0x0AE568 */
        r->a[1] = rd32(m, a1 + r->d[0] * 4u);       /* 0x0AE56C */
        push_long(m, r, 0x000AE574u);               /* 0x0AE570 bsr.w $af15e */
        if (pb_0AF15E(m, r) < 0) return -1;

        {
            uint32_t sp_d03 = r->a[7] - 16u;        /* 0x0AE574 movem.l d0-d3, -(a7) */
            r->a[7] = sp_d03;
            wr32(m, sp_d03 + 0u, r->d[0]);
            wr32(m, sp_d03 + 4u, r->d[1]);
            wr32(m, sp_d03 + 8u, r->d[2]);
            wr32(m, sp_d03 + 12u, r->d[3]);
            if (call_0AE004(m, r, 0x000AE57Cu) < 0) { /* 0x0AE578 bsr.w $ae004 */
                return -1;
            }
            r->d[0] = rd32(m, sp_d03 + 0u);         /* 0x0AE57C movem.l (a7)+, d0-d3 */
            r->d[1] = rd32(m, sp_d03 + 4u);
            r->d[2] = rd32(m, sp_d03 + 8u);
            r->d[3] = rd32(m, sp_d03 + 12u);
            r->a[7] = sp_d03 + 16u;
        }
    }

finish_overlay:
    push_long(m, r, 0x000AE58Au);                   /* 0x0AE586 bsr.w $af6d4 */
    if (pb_0AF6D4(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, save_d01 + 0u);               /* 0x0AE58A movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, save_d01 + 4u);
    r->a[7] = save_d01 + 8u;
    r->a[7] += 4u;                                  /* 0x0AE58E rts */
    return 0;
}
