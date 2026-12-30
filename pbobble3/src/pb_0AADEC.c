/* partial 0x0AADEC: draw HUD status/prompts for P1 and P2 (if 0x40796A set):
 * round/score or coin/start/continue/game-over prompts via 0x08D1D2/0x0027E2. */
#include "pb_auto.h"

/* ROM 0x0A9326: resolve ASCII character D0.b in font D1.b (0..4) to sprite
 * table entry pointer A1 (or fallback 0x017E24). */
static int sub_0A9326(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d1b = (uint8_t)(r->d[1] & 0xFFu);
    uint8_t d0b = (uint8_t)(r->d[0] & 0xFFu);
    int16_t d1w;
    int16_t d0w;
    uint32_t tbl;

    if (d1b >= 5u) {                                /* 0x0A9326..0x0A932A */
        r->a[1] = 0x00017E24u;                      /* 0x0A940C */
        r->a[7] += 4u;                              /* 0x0A9412 rts */
        return 0;
    }

    d1w = (int16_t)(int8_t)d1b;                     /* 0x0A932E ext.w d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)d1w;
    tbl = rd32(m, 0x0A9414u + (uint32_t)((int32_t)d1w * 4)); /* 0x0A9330 */
    r->a[1] = tbl;

    if (d1b == 3u) {                                /* 0x0A9338..0x0A933C */
        d0b = (uint8_t)(d0b - 0x30u);               /* 0x0A933E */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b >= 0x0Au) {                         /* 0x0A9342..0x0A934A */
            r->a[1] = 0x00017E24u;                  /* 0x0A940C */
            r->a[7] += 4u;                          /* 0x0A9412 rts */
            return 0;
        }
    } else if (d0b >= 0x30u && d0b < 0x3Au) {       /* 0x0A9352..0x0A935C */
        d0b = (uint8_t)(d0b - 0x30u);               /* 0x0A935E */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b >= 0x41u && d0b < 0x5Bu) {       /* 0x0A9366..0x0A9370 */
        d0b = (uint8_t)(d0b - 0x41u + 0x0Au);       /* 0x0A9372..0x0A9376 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b == 0x2Eu) {                      /* 0x0A937E */
        d0b = 0x25u;                                /* 0x0A9384 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b == 0x2Cu) {                      /* 0x0A938A */
        d0b = 0x24u;                                /* 0x0A9390 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b == 0x26u) {                      /* 0x0A9396 */
        d0b = 0x26u;                                /* 0x0A939C */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b == 0x3Cu) {                      /* 0x0A93A8 */
        if (d1b != 0u) {                            /* 0x0A93AE..0x0A93B0 */
            d0b = 0x27u;                            /* 0x0A93A2 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        }
    } else if (d0b == 0x27u && d1b == 0u) {         /* 0x0A93B4..0x0A93BC */
        d0b = 0x27u;                                /* 0x0A93BE */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b == 0x22u) {                      /* 0x0A93C4 */
        d0b = 0x27u;                                /* 0x0A93CA */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b == 0x2Du) {                      /* 0x0A93D0 */
        d0b = 0x2Au;                                /* 0x0A93D6 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b == 0x28u) {                      /* 0x0A93DC */
        d0b = 0x28u;                                /* 0x0A93E2 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b == 0x29u) {                      /* 0x0A93E8 */
        d0b = 0x29u;                                /* 0x0A93EE */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else {
        r->a[1] = 0x00017E24u;                      /* 0x0A940C */
        r->a[7] += 4u;                              /* 0x0A9412 rts */
        return 0;
    }

    d0w = (int16_t)(int8_t)d0b;                     /* 0x0A9404 ext.w d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0w;
    r->a[1] = rd32(m, tbl + (uint32_t)((int32_t)d0w * 4)); /* 0x0A9406 */
    r->a[7] += 4u;                                  /* 0x0A9412 rts */
    return 0;
}

/* ROM 0x0A9C68: draw null-terminated ASCII string at A1 using small font 0. */
static int sub_0A9C68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    r->d[0] &= 0xFFFF0000u;                         /* 0x0A9C68 clr.w d0 */

    for (;;) {
        uint8_t ch;
        uint8_t d3b;

        push_long(m, r, r->a[1]);                   /* 0x0A9C6A movem.l a1,-(a7) */
        r->a[7] -= 12u;                             /* 0x0A9C6E movem.l d0-d2,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);

        ch = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu)); /* 0x0A9C72 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                             /* 0x0A9C76 beq.b $a9c5e */
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0A9C5E movem.l (a7)+,d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            r->a[1] = rd32(m, r->a[7]);             /* 0x0A9C62 movem.l (a7)+,a1 */
            r->a[7] = sp + 4u;                      /* 0x0A9C66 rts */
            return 0;
        }

        if (ch == 0x20u) {                          /* 0x0A9C78..0x0A9C7C */
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0A9C7E movem.l (a7)+,d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
        } else {
            r->d[1] &= 0xFFFFFF00u;                 /* 0x0A9C84 move.b #$0,d1 */
            push_long(m, r, r->d[0]);               /* 0x0A9C88 movem.l d0,-(a7) */
            push_long(m, r, 0x0A9C90u);             /* 0x0A9C8C bsr.w $a9326 */
            sub_0A9326(m, r);
            r->d[0] = rd32(m, r->a[7]);             /* 0x0A9C90 movem.l (a7)+,d0 */
            r->a[7] += 4u;
            d3b = (uint8_t)(r->d[0] & 0xFFu);       /* 0x0A9C94 move.b d0,d3 */
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;

            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0A9C96 movem.l (a7)+,d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;

            if (d3b == 0x29u) {                     /* 0x0A9C9A..0x0A9C9E */
                r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) - 4u)); /* 0x0A9CA0 */
            }

            push_word(m, r, 0x0000u);               /* 0x0A9CA4 */
            push_word(m, r, 0x0127u);               /* 0x0A9CA8 */
            push_word(m, r, (uint16_t)(r->d[2] & 0xFFFFu)); /* 0x0A9CAC */
            push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu)); /* 0x0A9CAE */
            push_word(m, r, 0x0000u);               /* 0x0A9CB0 */
            push_long(m, r, r->a[1]);               /* 0x0A9CB4 */
            push_long(m, r, 0x0A9CBCu);             /* 0x0A9CB6 jsr $2a70 */
            Pb_002A70(m, r);
            r->a[7] += 14u;                         /* 0x0A9CBC lea $e(a7),a7 */
        }

        r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) + 8u)); /* 0x0A9CC0 */
        r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 1u)); /* 0x0A9CC4 */
        r->a[1] = rd32(m, r->a[7]);                 /* 0x0A9CC8 movem.l (a7)+,a1 */
        r->a[7] += 4u;
    }
}

/* ROM 0x0AB082: shared prompt text body for 0x0AB07E (P1) and 0x0AB078 (P2). */
static int sub_0AB082(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w41f772;
    uint16_t w41f76c;
    uint8_t b41f84c;

    if (rd8(m, 0x40796Fu) == 0u                     /* 0x0AB082 */
        && rd8(m, 0x40AFE5u) == 0u
        && rd8(m, 0x40AFE4u) == 0u
        && rd16(m, 0x41F772u) != 0x000Au) {
        r->a[7] += 4u;                              /* rts */
        return 0;
    }

    r->d[2] = set_word(r->d[2], 0u);                /* 0x0AB0AA move.w #$0,d2 */
    w41f76c = rd16(m, 0x41F76Cu);
    w41f772 = rd16(m, 0x41F772u);
    b41f84c = rd8(m, 0x41F84Cu);

    if (w41f76c == 8u) {
        if (rd16(m, 0x405BE0u) != 0u) {
            if ((b41f84c & 0x20u) == 0u) {
                r->a[7] += 4u;
                return 0;
            }
            r->a[1] = 0x000AB13Cu;
            return sub_0A9C68(m, r);
        }
    } else if (w41f772 == 1u || w41f772 == 2u) {    /* 0x0AB0BA..0x0AB0CC */
        /* goto 0AB0F0 */
    } else if (w41f772 == 0x0Au) {
        if ((b41f84c & 0x20u) == 0u) {
            r->a[1] = 0x000AB130u;
        }
        return sub_0A9C68(m, r);
    } else {
        if (rd16(m, 0x405BE0u) != 0u) {
            if ((b41f84c & 0x20u) == 0u) {
                r->a[7] += 4u;
                return 0;
            }
            r->a[1] = 0x000AB13Cu;
            return sub_0A9C68(m, r);
        }
    }

    /* 0x0AB0F0: */
    if ((b41f84c & 0x20u) == 0u) {                  /* 0x0AB0F0..0x0AB0F8 */
        r->a[1] = 0x000AB126u;                      /* 0x0AB0FE lea $ab126,a1 */
    }
    return sub_0A9C68(m, r);                        /* 0x0AB0FA / 0x0AB104 bra.w $a9c68 */
}

/* ROM 0x0AB07E: P1 prompt text at X=8. */
static int sub_0AB07E(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], 8u);                /* 0x0AB07E move.w #$8,d1 */
    return sub_0AB082(m, r);
}

/* ROM 0x0AB078: P2 prompt text at X=0xD0. */
static int sub_0AB078(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], 0xD0u);             /* 0x0AB078 move.w #$d0,d1 */
    return sub_0AB082(m, r);                        /* 0x0AB07C bra.b $ab082 */
}

int Pb_0AADEC(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->a[7] -= 8u;                                  /* 0x0AADEC movem.l a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    if (rd8(m, 0x40AFE4u) == 0u) {                  /* 0x0AADF0 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x0AAE18: P1 side */
    if (rd8(m, 0x40AFE5u) != 0u || rd8(m, 0x40AFE4u) != 0u) { /* 0x0AAE18..0x0AAE26 */
        /* 0x0AAE96: */
        r->d[0] = set_word(r->d[0], 0u);            /* 0x0AAE96 move.w #$0,d0 */
        push_long(m, r, r->a[0]);                   /* 0x0AAE9A movem.l a0,-(a7) */
        push_long(m, r, 0x0AAEA4u);                 /* 0x0AAE9E jsr $8d1d2 */
        rc = Pb_08D1D2(m, r);
        if (rc < 0) {
            return rc;
        }
        r->a[1] = r->a[0];                          /* 0x0AAEA4 movea.l a0,a1 */
        r->a[0] = rd32(m, r->a[7]);                 /* 0x0AAEA6 movem.l (a7)+,a0 */
        r->a[7] += 4u;
        r->d[0] = r->a[1];                          /* 0x0AAEAA move.l a1,d0 */
        if (r->d[0] != 0u) {                        /* 0x0AAEAC..0x0AAEAE */
            push_long(m, r, 0x0AAEB4u);             /* 0x0AAEB0 bsr.w $ab07e */
            sub_0AB07E(m, r);
        } else {
            push_long(m, r, 0x0AAEBCu);             /* 0x0AAEB6 jsr $27e2 (no capture reaches it yet, not counted) */
            rc = Pb_0027E2(m, r);
            if (rc < 0) {
                return rc;
            }
            if ((uint8_t)(r->d[0] & 0xFFu) != 0u) {
                if ((rd8(m, 0x41F84Cu) & 0x20u) != 0u) {
                    r->d[1] = set_word(r->d[1], 8u);
                    r->d[2] = set_word(r->d[2], 0u);
                    r->a[1] = 0x000AB068u;
                    push_long(m, r, 0x0AAEDEu);
                    sub_0A9C68(m, r);
                } else {
                    r->d[1] = set_word(r->d[1], 8u);
                    r->d[2] = set_word(r->d[2], 0u);
                    r->a[1] = 0x000AB15Au;
                    push_long(m, r, 0x0AAEE4u);
                    sub_0A9C68(m, r);
                }
            } else if ((rd8(m, 0x41F84Cu) & 0x20u) != 0u) {
                r->d[1] = set_word(r->d[1], 8u);
                r->d[2] = set_word(r->d[2], 0u);
                r->a[1] = 0x000AB044u;
                push_long(m, r, 0x0AAECEu);
                sub_0A9C68(m, r);
            } else {
                r->d[1] = set_word(r->d[1], 8u);
                r->d[2] = set_word(r->d[2], 0u);
                r->a[1] = 0x000AB15Au;
                push_long(m, r, 0x0AAEE4u);
                sub_0A9C68(m, r);
            }
        }
    } else {
        /* 0x0AAE28 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x0AAEFC: P2 side */
    if (rd8(m, 0x40796Au) != 0u) {                  /* 0x0AAEFC..0x0AAF02 */
        if (rd8(m, 0x40AFE5u) != 0u || rd8(m, 0x40AFE4u) != 0u) { /* 0x0AAF06..0x0AAF14 */
            /* 0x0AAF84: */
            r->d[0] = set_word(r->d[0], 1u);        /* 0x0AAF84 move.w #$1,d0 */
            push_long(m, r, r->a[0]);               /* 0x0AAF88 movem.l a0,-(a7) */
            push_long(m, r, 0x0AAF92u);             /* 0x0AAF8C jsr $8d1d2 */
            rc = Pb_08D1D2(m, r);
            if (rc < 0) {
                return rc;
            }
            r->a[1] = r->a[0];                      /* 0x0AAF92 movea.l a0,a1 */
            r->a[0] = rd32(m, r->a[7]);             /* 0x0AAF94 movem.l (a7)+,a0 */
            r->a[7] += 4u;
            r->d[0] = r->a[1];                      /* 0x0AAF98 move.l a1,d0 */
            if (r->d[0] != 0u) {                    /* 0x0AAF9A..0x0AAF9C */
                push_long(m, r, 0x0AAFA2u);         /* 0x0AAF9E bsr.w $ab078 */
                sub_0AB078(m, r);
            } else {
                push_long(m, r, 0x0AAFAAu);         /* 0x0AAFA4 jsr $27e2 (no capture reaches it yet, not counted) */
                rc = Pb_0027E2(m, r);
                if (rc < 0) {
                    return rc;
                }
                if ((uint8_t)(r->d[0] & 0xFFu) != 0u) {
                    if ((rd8(m, 0x41F84Cu) & 0x20u) != 0u) {
                        r->d[1] = set_word(r->d[1], 0xD0u);
                        r->d[2] = set_word(r->d[2], 0u);
                        r->a[1] = 0x000AB068u;
                        push_long(m, r, 0x0AAFCCu);
                        sub_0A9C68(m, r);
                    } else {
                        r->d[1] = set_word(r->d[1], 0xD0u);
                        r->d[2] = set_word(r->d[2], 0u);
                        r->a[1] = 0x000AB15Au;
                        push_long(m, r, 0x0AAFD2u);
                        sub_0A9C68(m, r);
                    }
                } else if ((rd8(m, 0x41F84Cu) & 0x20u) != 0u) {
                    r->d[1] = set_word(r->d[1], 0xD0u);
                    r->d[2] = set_word(r->d[2], 0u);
                    r->a[1] = 0x000AB044u;
                    push_long(m, r, 0x0AAFBCu);
                    sub_0A9C68(m, r);
                } else {
                    r->d[1] = set_word(r->d[1], 0xD0u);
                    r->d[2] = set_word(r->d[2], 0u);
                    r->a[1] = 0x000AB15Au;
                    push_long(m, r, 0x0AAFD2u);
                    sub_0A9C68(m, r);
                }
            }
        } else {
            /* 0x0AAF16 (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0AAFEA movem.l (a7)+,a0-a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x0AAFEE rts */
    return 0;
}
