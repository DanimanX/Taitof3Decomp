/* ROM 0x0ABBF2: Update player character animation state, sound, and sprite draw. */
#include "pb_auto.h"

/* ROM 0x0AE15C: Play character voice/SFX on state change when sound table entry differs from last. */
static int pb_0AE15C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    push_long(m, r, r->a[1]);                       /* 0x0AE15C movem.l a1, -(a7) */

    uint16_t mode72 = rd16(m, 0x0041F772u);
    if (mode72 != 0x001Au && mode72 != 0x0010u && mode72 != 0x0011u) { /* 0x0AE160..0x0AE180 */
        uint16_t d1 = 0u;                           /* 0x0AE184 clr.w d1 */
        uint16_t d0 = (uint16_t)rd8(m, a0 + 0x3Fu); /* 0x0AE186..0x0AE188 */
        if (d0 != 0u) {                             /* 0x0AE18C beq.b $ae19a */
            d0--;                                   /* 0x0AE18E subi.w #$1, d0 */
            do {
                d1 = (uint16_t)(d1 + 0x14u);        /* 0x0AE192 addi.w #$14, d1 */
            } while (d0-- != 0u);                   /* 0x0AE196 dbra d0, $ae192 */
            d0 = 0xFFFFu;
        }
        r->d[1] = set_word(r->d[1], d1);

        d0 = (uint16_t)rd8(m, a0 + 0x56u);          /* 0x0AE19A..0x0AE19C */
        r->d[0] = d0;
        if ((uint8_t)d0 != 5u || rd16(m, a0 + 0xCCu) >= 7u) { /* 0x0AE1A0..0x0AE1AC */
            d0 = (uint16_t)((d0 << 1) + d1);        /* 0x0AE1B0..0x0AE1B2 */
            uint32_t a1;
            if ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) { /* 0x0AE1B4 */
                if (rd16(m, 0x0041F76Cu) == 3u) {   /* 0x0AE1BE */
                    if (mode72 == 0x001Au || mode72 == 0x000Au) {
                        a1 = (rd8(m, 0x0041F87Cu) == 1u) ? 0x000AE3CAu : 0x000AE302u;
                    } else {
                        a1 = (rd8(m, 0x0041F85Eu) == 1u) ? 0x000AE3CAu : 0x000AE302u;
                    }
                } else {
                    a1 = 0x000AE302u;               /* 0x0AE1C8 */
                }
            } else {
                a1 = 0x000AE23Au;                   /* 0x0AE202 */
            }
            r->a[1] = a1;
            uint16_t snd = rd16(m, a1 + (uint32_t)(int32_t)(int16_t)d0); /* 0x0AE208 */
            r->d[0] = set_word(r->d[0], snd);
            wr16(m, a0 + 0x8Au, snd);               /* 0x0AE20C */
            if (snd != 0xFFFFu) {                   /* 0x0AE210 */
                if (snd != rd16(m, a0 + 0x8Cu)) {   /* 0x0AE21A */
                    push_word(m, r, snd);           /* 0x0AE220 */
                    push_long(m, r, 0x000AE228u);   /* 0x0AE222 jsr $3c72.l */
                    if (Pb_003C72(m, r) < 0) return -1;
                    r->a[7] += 2u;                  /* 0x0AE228 lea.l $2(a7), a7 */
                }
            }
            snd = rd16(m, a0 + 0x8Au);              /* 0x0AE22C */
            r->d[0] = set_word(r->d[0], snd);
            wr16(m, a0 + 0x8Cu, snd);               /* 0x0AE230 */
        }
    }

    r->a[1] = rd32(m, r->a[7]);                     /* 0x0AE234 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0AE238 rts */
    return 0;
}

/* ROM 0x0AF15E: Compute character sprite screen position, palette D2, and flip D3. */
static int pb_0AF15E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d3 = (uint32_t)rd8(m, a0 + 0x3Fu);     /* 0x0AF15E..0x0AF160 */
    uint32_t a2 = rd32(m, 0x000AF594u + (uint32_t)((int32_t)(int16_t)d3 * 4)); /* 0x0AF164 */
    r->a[2] = a2;

    uint16_t d0, d1, d2;
    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {      /* 0x0AF16C */
        d3 = (d3 & 0xFFFFFF00u) | 1u;               /* 0x0AF178 move.b #$1, d3 */
        d2 = rd16(m, a2 + 4u);                      /* 0x0AF17C */
        d1 = rd16(m, a2 + 8u);                      /* 0x0AF180 */
        d0 = rd16(m, a2 + 10u);                     /* 0x0AF184 */
        if (rd16(m, 0x0041F76Eu) == 1u) {           /* 0x0AF188 */
            d0 = (uint16_t)(d0 + 0x48u);            /* 0x0AF194 */
        }
    } else {
        d3 &= 0xFFFFFF00u;                          /* 0x0AF19A clr.b d3 */
        d2 = rd16(m, a2 + 6u);                      /* 0x0AF19C */
        int use_alt = 0;
        if (rd8(m, 0x0040AFE5u) == 2u && rd8(m, 0x0040796Au) == 0u) {
            use_alt = 1;
        } else if (rd16(m, 0x0041F76Cu) == 3u) {
            uint16_t m72 = rd16(m, 0x0041F772u);
            if (m72 == 0x1Au || m72 == 0x0Au) {
                if (rd8(m, 0x0041F87Cu) == 1u) use_alt = 1;
            } else {
                if (rd8(m, 0x0041F85Eu) == 1u) use_alt = 1;
            }
        }
        if (use_alt) {
            d2 = rd16(m, a2 + 4u);                  /* 0x0AF1E6 */
        }
        d1 = rd16(m, a2 + 8u);                      /* 0x0AF1EA */
        d0 = rd16(m, a2 + 12u);                     /* 0x0AF1EE */
        if (rd16(m, 0x0041F76Eu) == 1u) {           /* 0x0AF1F2 */
            d0 = (uint16_t)(d0 + 0x48u);            /* 0x0AF1FE */
        }
    }

    if (rd8(m, a0 + 0x3Fu) == 8u) {                 /* 0x0AF202..0x0AF2BE */
        uint8_t st = rd8(m, a0 + 0x56u);
        uint8_t f6 = rd8(m, a0 + 6u);
        if ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) {
            if (st == 9u) {
                /* no change */
            } else if (st == 10u && f6 >= 0x15u) {
                d2 = 0x014Au;
            }
        } else {
            if (st == 9u) {
                if (f6 >= 0x0Du) d0 = (uint16_t)(d0 + 0x20u);
            } else if (st == 10u) {
                if (f6 < 0x15u) d0 = (uint16_t)(d0 + 0x20u);
                else d2 = 0x014Au;
            } else if (st == 3u) {
                if (f6 == 5u) d0 = (uint16_t)(d0 + 0x20u);
            } else if (st == 4u) {
                if (f6 == 0x0Cu) d0 = (uint16_t)(d0 + 0x20u);
            } else if (st == 5u) {
                if (f6 == 4u || f6 == 9u) d0 = (uint16_t)(d0 + 0x20u);
            } else if (st == 8u) {
                if (f6 >= 2u) d0 = (uint16_t)(d0 + 0x20u);
            }
        }
    }

    r->d[3] = d3;
    r->d[2] = set_word(r->d[2], d2);
    r->d[1] = set_word(r->d[1], d1);
    r->d[0] = set_word(r->d[0], d0);
    r->a[7] += 4u;                                  /* 0x0AF2C2 rts */
    return 0;
}

/* ROM 0x0ADF38: Adjust sprite coordinates (D0, D1) for 2P versus mode layout. */
static int pb_0ADF38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    if (rd16(m, 0x0041F76Eu) == 2u) {               /* 0x0ADF38 */
        r->a[7] -= 16u;                             /* 0x0ADF42 movem.l d2-d3/a1-a2, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[2]);
        wr32(m, r->a[7] + 4u, r->d[3]);
        wr32(m, r->a[7] + 8u, r->a[1]);
        wr32(m, r->a[7] + 12u, r->a[2]);

        uint16_t c = (uint16_t)rd8(m, a0 + 0x3Fu);
        uint32_t a2 = 0x000ADF8Eu + (uint32_t)(int32_t)(int16_t)(c << 3);
        uint16_t d2 = (uint16_t)(rd16(m, 0x0041F802u) + rd16(m, a2 + 4u));
        uint32_t a1 = rd32(m, 0x000AF594u + (uint32_t)((int32_t)(int16_t)c * 4));
        d2 = (uint16_t)(d2 - rd16(m, a1 + 8u));
        r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) + d2));
        if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
            r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + rd16(m, a2)));
        } else {
            r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + rd16(m, a2 + 2u)));
        }

        r->d[2] = rd32(m, r->a[7] + 0u);
        r->d[3] = rd32(m, r->a[7] + 4u);
        r->a[1] = rd32(m, r->a[7] + 8u);
        r->a[2] = rd32(m, r->a[7] + 12u);
        r->a[7] += 16u;
    }
    r->a[7] += 4u;                                  /* 0x0ADF8C rts */
    return 0;
}

/* ROM 0x0AE004: Adjust for 2P layout via 0x0ADF38 and submit character sprite via 0x002A70. */
static int pb_0AE004(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000AE008u);                   /* 0x0AE004 bsr.w $adf38 */
    if (pb_0ADF38(m, r) < 0) return -1;

    r->a[7] -= 16u;                                 /* 0x0AE008 movem.l d0-d3, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);

    uint16_t d0 = (uint16_t)((r->d[0] & 0xFFFFu) + rd16(m, 0x0041F784u));
    r->d[0] = set_word(r->d[0], d0);
    uint16_t d1 = (uint16_t)((r->d[1] & 0xFFFFu) + rd16(m, 0x0041F786u));
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, (uint16_t)(r->d[3] & 0xFFFFu));
    push_word(m, r, (uint16_t)(r->d[2] & 0xFFFFu));
    push_word(m, r, d1);
    push_word(m, r, d0);
    push_word(m, r, 0u);
    push_long(m, r, r->a[1]);
    push_long(m, r, 0x000AE02Cu);                   /* 0x0AE026 jsr $2a70.l */
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 14u;

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                  /* 0x0AE034 rts */
    return 0;
}

/* partial 0x0AF6D4: Draw extra overlay sprite for character 5 (returns immediately otherwise). */
static int pb_0AF6D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    push_long(m, r, r->d[2]);                       /* 0x0AF6D4 movem.l d2, -(a7) */
    if (rd8(m, a0 + 0x3Fu) == 5u) {                 /* 0x0AF6D8 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->d[2] = rd32(m, r->a[7]);                     /* 0x0AF834 movem.l (a7)+, d2 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0AF838 rts */
    return 0;
}

/* partial 0x0AE492: Advance character animation script, play SFX, and draw character sprite. */
static int pb_0AE492(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    r->a[7] -= 16u;                                 /* 0x0AE492 movem.l d0-d2/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    push_long(m, r, 0x000AE49Au);                   /* 0x0AE496 bsr.w $ae15c */
    if (pb_0AE15C(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;

    r->a[7] -= 8u;                                  /* 0x0AE49E movem.l d0-d1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    uint32_t a1, a2;
    uint32_t d3;
    for (;;) {
        wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u)); /* 0x0AE4A2 bclr.b #$2, (a0) */
        d3 = (uint32_t)rd8(m, a0 + 0x3Fu);          /* 0x0AE4A6..0x0AE4A8 */
        a2 = rd32(m, 0x000AF594u + (uint32_t)((int32_t)(int16_t)d3 * 4)); /* 0x0AE4AC */
        a2 = rd32(m, a2);                           /* 0x0AE4B4 movea.l (a2), a2 */
        r->a[2] = a2;
        d3 = (uint32_t)rd8(m, a2 + (uint32_t)(int32_t)(int16_t)(r->d[2] & 0xFFFFu)); /* 0x0AE4B8 */
        r->d[3] = d3;
        if ((uint8_t)d3 != 0xFFu) break;            /* 0x0AE4BC */
        wr8(m, a0 + 0x56u, 0u);                     /* 0x0AE4C2 */
        r->d[2] &= 0xFFFF0000u;                     /* 0x0AE4C6 clr.w d2 */
        wr8(m, a0 + 7u, 0u);                        /* 0x0AE4C8 */
        wr8(m, a0 + 6u, 0u);                        /* 0x0AE4CC */
    }

    a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)d3 * 4)); /* 0x0AE4D2..0x0AE4D8 */
    uint16_t d2 = rd16(m, a1);                      /* 0x0AE4DC move.w (a1)+, d2 */
    a1 += 2u;
    r->d[2] = set_word(r->d[2], d2);
    if (d2 == 0xFFFFu) {                            /* 0x0AE4DE */
        d2 = (uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u); /* 0x0AE4E4..0x0AE4EA */
        r->d[2] = d2;
    }

    uint8_t cnt = rd8(m, a1);                       /* 0x0AE4EE move.b (a1)+, d0 */
    a1 += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | cnt;
    if (cnt == 0u) {                                /* 0x0AE4F0 */
        r->d[2] = set_word(r->d[2], 0xFFFFu);       /* 0x0AE582 */
        r->a[1] = a1;
    } else {
        uint8_t wait = rd8(m, a1);                  /* 0x0AE4F4 move.b (a1)+, d1 */
        a1 += 1u;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | wait;
        if (wait == 0x80u) {                        /* 0x0AE4F8..0x0AE4FC -> 0x0AE590 */
            if (rd8(m, a0 + 0x3Fu) == 7u && rd8(m, a0 + 0x56u) >= 2u &&
                rd8(m, a0 + 0x56u) < 5u && rd8(m, a0 + 6u) >= 7u) { /* 0x0AE590..0x0AE5B4 */
                return -1;                          /* 0x0AE5B8 (no capture reaches it yet) */
            }
            a2 = rd32(m, a1);                       /* 0x0AE65C movea.l (a1)+, a2 */
            a1 += 4u;
            r->a[2] = a2;
            uint32_t a1_cur;
            int jump_draw = 0;
            int abort_to_ae582 = 0;
            for (;;) {                              /* 0x0AE662 */
                a1_cur = a1 + (uint32_t)rd8(m, a0 + 6u) * 2u;
                uint8_t op = rd8(m, a1_cur);
                if (op == 0xFFu) {                  /* 0x0AE66C */
                    wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u)); /* 0x0AE6EA */
                    wr8(m, a0 + 7u, 0u);
                    wr8(m, a0 + 6u, 0u);
                    if (rd8(m, a0 + 0x3Fu) == 7u && rd8(m, a0 + 0x56u) == 6u) {
                        wr8(m, a0 + 6u, 5u);
                    }
                    break;
                } else if (op == 0xFEu) {           /* 0x0AE674 */
                    wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));
                    abort_to_ae582 = 1;
                    break;
                } else if (op == 0xFDu) {           /* 0x0AE67C */
                    a1_cur = a1 + (uint32_t)(uint16_t)(rd8(m, a0 + 6u) - 1u) * 2u;
                    wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));
                    jump_draw = 1;
                    break;
                } else if (op >= 0x80u) {           /* 0x0AE684 */
                    wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));
                    wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) - (op & 0x0Fu)));
                } else {
                    uint8_t w = rd8(m, a1_cur + 1u);
                    if (w > rd8(m, a0 + 7u)) {      /* 0x0AE690..0x0AE696 */
                        wr8(m, a0 + 7u, (uint8_t)(rd8(m, a0 + 7u) + 1u));
                        break;
                    } else {
                        wr8(m, a0 + 7u, 0u);        /* 0x0AE6D4 */
                        wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u));
                    }
                }
            }
            if (abort_to_ae582) {
                r->d[2] = set_word(r->d[2], 0xFFFFu); /* 0x0AE582 */
                r->a[1] = a1;
            } else {
                if (!jump_draw) {                   /* 0x0AE70C */
                    a1_cur = a1 + (uint32_t)rd8(m, a0 + 6u) * 2u;
                }
                uint32_t d0v = (uint32_t)rd8(m, a1_cur); /* 0x0AE71A */
                r->d[0] = d0v;
                r->d[1] = (uint32_t)rd8(m, a0 + 6u);
                r->a[1] = rd32(m, a2 + d0v * 4u);   /* 0x0AE71E */
                push_long(m, r, 0x000AE726u);       /* 0x0AE722 bsr.w $af15e */
                if (pb_0AF15E(m, r) < 0) return -1;
                wr16(m, a0 + 0xC0u, (uint16_t)(r->d[0] & 0xFFFFu)); /* 0x0AE726 */
                wr16(m, a0 + 0xC2u, (uint16_t)(r->d[1] & 0xFFFFu)); /* 0x0AE72A */
                push_long(m, r, 0x000AE732u);       /* 0x0AE72E bsr.w $ae004 */
                if (pb_0AE004(m, r) < 0) return -1;
            }
        } else if (wait == 0x90u || wait == 0xA0u || wait == 0xB0u ||
            wait == 0xC0u || wait == 0xD0u || wait == 0xE0u || wait == 0xF0u) {
            return -1;
        } else {
        if (wait != 0u && wait > rd8(m, a0 + 7u)) { /* 0x0AE4F6, 0x0AE538..0x0AE53E */
            wr8(m, a0 + 7u, (uint8_t)(rd8(m, a0 + 7u) + 1u)); /* 0x0AE540 */
        } else {
            wr8(m, a0 + 7u, 0u);                    /* 0x0AE548 */
            wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u)); /* 0x0AE54C */
        }
        if (cnt <= rd8(m, a0 + 6u)) {               /* 0x0AE552..0x0AE558 */
            wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u)); /* 0x0AE55A bset #2, (a0) */
            wr8(m, a0 + 7u, 0u);                    /* 0x0AE55E */
            wr8(m, a0 + 6u, 0u);                    /* 0x0AE562 */
        }
        uint32_t frame = (uint32_t)rd8(m, a0 + 6u); /* 0x0AE566..0x0AE568 */
        r->d[0] = frame;
        a1 = rd32(m, a1 + (uint32_t)((int32_t)(int16_t)frame * 4)); /* 0x0AE56C */
        r->a[1] = a1;

        push_long(m, r, 0x000AE574u);               /* 0x0AE570 bsr.w $af15e */
        if (pb_0AF15E(m, r) < 0) return -1;

        r->a[7] -= 16u;                             /* 0x0AE574 movem.l d0-d3, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);
        wr32(m, r->a[7] + 12u, r->d[3]);
            push_long(m, r, 0x000AE57Cu);           /* 0x0AE578 bsr.w $ae004 */
            if (pb_0AE004(m, r) < 0) return -1;
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->d[3] = rd32(m, r->a[7] + 12u);
            r->a[7] += 16u;
        }
    }

    push_long(m, r, 0x000AE58Au);                   /* 0x0AE586 bsr.w $af6d4 */
    if (pb_0AF6D4(m, r) < 0) return -1;

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AE58A movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x0AE58E rts */
    return 0;
}

int Pb_0ABBF2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d2 = (uint32_t)rd8(m, a0 + 0x56u);     /* 0x0ABBF2..0x0ABBF4 */
    r->d[2] = d2;

    if ((uint8_t)d2 != rd8(m, a0 + 0x57u)) {        /* 0x0ABBF8..0x0ABBFC */
        if (rd8(m, a0 + 0x3Fu) == 5u && (uint8_t)d2 >= 2u && (uint8_t)d2 < 5u) { /* 0x0ABBFE..0x0ABC14 */
            wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) & ~0x01u)); /* 0x0ABC16 */
            wr8(m, a0 + 0xC8u, 0u);                 /* 0x0ABC1E */
            wr8(m, a0 + 0xC9u, 0u);                 /* 0x0ABC22 */
            wr8(m, a0 + 0xCAu, 0u);                 /* 0x0ABC26 */
        }
        wr8(m, a0 + 0x57u, (uint8_t)d2);            /* 0x0ABC2A */
        wr8(m, a0 + 0x58u, 0u);                     /* 0x0ABC2E */
        wr8(m, a0 + 0x59u, 0u);                     /* 0x0ABC32 */
        wr8(m, a0 + 0x5Cu, 0u);                     /* 0x0ABC36 */
        wr8(m, a0 + 0x5Du, 0u);                     /* 0x0ABC3A */
        wr8(m, a0 + 0xC4u, 0u);                     /* 0x0ABC3E */
        wr8(m, a0 + 0xC5u, 0u);                     /* 0x0ABC42 */
        wr8(m, a0 + 0xC6u, 0u);                     /* 0x0ABC46 */
        wr8(m, a0 + 0xC7u, 0u);                     /* 0x0ABC4A */
    }

    uint8_t save6 = rd8(m, a0 + 6u);                /* 0x0ABC4E */
    uint8_t save7 = rd8(m, a0 + 7u);                /* 0x0ABC52 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | save6;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | save7;
    wr8(m, a0 + 6u, rd8(m, a0 + 0x58u));            /* 0x0ABC56 */
    wr8(m, a0 + 7u, rd8(m, a0 + 0x59u));            /* 0x0ABC5C */

    push_long(m, r, 0x000ABC68u);                   /* 0x0ABC62 jsr $ae492.l */
    if (pb_0AE492(m, r) < 0) return -1;

    wr8(m, a0 + 0x58u, rd8(m, a0 + 6u));            /* 0x0ABC68 */
    wr8(m, a0 + 0x59u, rd8(m, a0 + 7u));            /* 0x0ABC6E */
    wr8(m, a0 + 6u, (uint8_t)(r->d[0] & 0xFFu));    /* 0x0ABC74 */
    wr8(m, a0 + 7u, (uint8_t)(r->d[1] & 0xFFu));    /* 0x0ABC78 */

    if ((rd8(m, a0) & 0x04u) != 0u) {               /* 0x0ABC7C */
        uint8_t st = rd8(m, a0 + 0x56u);
        if (st != 8u && st != 9u && st != 10u) {    /* 0x0ABC82..0x0ABC98 */
            if ((rd8(m, 0x0041F83Eu) & 0x02u) != 0u) { /* 0x0ABC9A */
                wr8(m, a0 + 0x56u, 7u);             /* 0x0ABCDE */
            } else if (rd16(m, 0x0041F76Cu) == 1u) { /* 0x0ABCA4 */
                wr8(m, a0 + 0x56u, 1u);             /* 0x0ABCCE */
            } else {
                uint8_t b = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? rd8(m, 0x0041F83Cu) : rd8(m, 0x0041F83Du);
                if ((b & 0x02u) != 0u) {            /* 0x0ABCAE..0x0ABCCC */
                    wr8(m, a0 + 0x56u, 6u);         /* 0x0ABCD6 */
                } else {
                    wr8(m, a0 + 0x56u, 1u);         /* 0x0ABCCE */
                }
            }
        }
    }

    r->a[7] += 4u;                                  /* 0x0ABCE4 rts */
    return 0;
}
