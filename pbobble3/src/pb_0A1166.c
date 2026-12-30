/* ROM 0x0A1166: run round-over / stage-clear frame update (mode 4): reset counter, update P1/P2 state, AI/input, board/score, and sprite/object sync. */
#include "pb_auto.h"

/* ROM 0x0A81DC: select P1 (0x0A81E8) or P2 (0x0A829E) state load based on 0x41F85E == 1. */
static int sub_0A81DC(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A81DC..0x0A81E4 */
        return Pb_0A81E8(m, r);                     /* fall through to 0x0A81E8 */
    }
    return Pb_0A829E(m, r);                         /* 0x0A81E4 bne.w $a829e */
}

/* partial 0x0B5062: dispatch P1 CPU/player input step when 0x40AFE5 != 1 (calls Pb_0B04CA). */
static int sub_0B5062(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0040AFE5u) == 1u) {                /* 0x0B5062..0x0B506A */
        wr8(m, 0x0041F831u, 0u);                    /* 0x0B50BE (no capture reaches it yet, not counted) */
        wr8(m, 0x0041F832u, 0u);                    /* 0x0B50C4 (no capture reaches it yet, not counted) */
        if (rd16(m, 0x0041F772u) == 2u) {           /* 0x0B50CA..0x0B50D2 (no capture reaches it yet, not counted) */
            return -1;
        }
    }
    return Pb_0B04CA(m, r);                         /* 0x0B506E -> 0x0B50B8 jmp $b04ca.l */
}

/* 0x0B3CC6 (no capture reaches it yet, not counted) */
static int sub_0B3CC6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, a2, a3, a4;
    uint16_t d0w, d1w, d2w;
    uint16_t m6e = rd16(m, 0x0041F76Eu);

    push_long(m, r, r->a[4]);                       /* 0x0B3CC6 movem.l d0-d2/a0-a4,-(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    a0 = r->a[0];
    a4 = r->a[4];
    if (m6e == 0u) {                                /* 0x0B3CCA */
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x001170C0u : 0x001172BCu;
    } else if (m6e == 1u) {                         /* 0x0B3CD4 */
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x00180404u : 0x00180600u;
    } else {
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x001540E4u : 0x001542E0u;
    }

    d0w = (uint16_t)((int16_t)(int8_t)rd8(m, a0 + 0x10u) << 2); /* 0x0B3D2A..0x0B3D30 */
    a2 += (uint32_t)(int32_t)(int16_t)d0w;          /* 0x0B3D32 */
    a2 = rd32(m, a2);                               /* 0x0B3D34 */
    d1w = 0u;                                       /* 0x0B3D36 */

    for (;;) {
        d2w = rd16(m, a2);                          /* 0x0B3D38 */
        if ((int16_t)d2w < 0) {                     /* 0x0B3D3A bmi */
            if (m6e == 0u || m6e == 1u) {           /* 0x0B3D6A..0x0B3D7C */
                wr16(m, 0x0041F78Cu, 0x2000u);      /* 0x0B3D7E */
            } else {
                wr32(m, 0x0041F680u, 0xFFFFFFFFu);  /* 0x0B3D8A */
                wr16(m, 0x0041F78Cu, rd16(m, a2 + 6u));
            }
            goto done;
        }
        a3 = a4 + (uint32_t)(int32_t)(int16_t)d2w;  /* 0x0B3D3E..0x0B3D40 */
        if ((rd8(m, a3) & 0x80u) != 0u) {           /* 0x0B3D42 */
            wr32(m, 0x0041F680u, a4 + (uint32_t)(int32_t)(int16_t)d2w); /* 0x0B3D5A */
            wr16(m, 0x0041F78Cu, rd16(m, a2 + 6u)); /* 0x0B3D60 */
            break;
        }
        d1w = (uint16_t)(d1w + 1u);                 /* 0x0B3D48 */
        a2 += 8u;                                   /* 0x0B3D4C */
    }

    if (m6e == 0u) {                                /* 0x0B3D9C */
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x00132308u : 0x00132504u;
    } else if (m6e == 1u) {
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x001A4DDCu : 0x001A4FD8u;
    } else {
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x00167B9Cu : 0x00167D98u;
    }
    d0w = (uint16_t)((int16_t)(int8_t)rd8(m, a0 + 0x10u) << 2); /* 0x0B3DFC..0x0B3E02 */
    a2 = rd32(m, a2 + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0B3E04..0x0B3E06 */
    a2 += (uint32_t)(uint16_t)(d1w * 10u);          /* 0x0B3E08..0x0B3E0E */
    wr8(m, 0x0041F855u, rd8(m, a2 + 8u));           /* 0x0B3E10 */
    wr8(m, 0x0041F856u, rd8(m, a2 + 9u));           /* 0x0B3E18 */
    d2w = rd16(m, a2);                              /* 0x0B3E20 */
    wr32(m, 0x0041F694u, a4 + (uint32_t)(int32_t)(int16_t)d2w); /* 0x0B3E22..0x0B3E26 */

done:
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B3E2C */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[3] = rd32(m, r->a[7] + 24u);
    r->a[4] = rd32(m, r->a[7] + 28u);
    r->a[7] += 32u;
    r->a[7] += 4u;                                  /* 0x0B3E30 rts */
    return 0;
}

/* 0x0B4CBE (no capture reaches it yet, not counted) */
static int sub_0B4CBE(const f3mem_t *m, f3regs_t *r)
{
    int16_t col = (int16_t)(int8_t)r->d[1];         /* 0x0B4CC2 */
    int16_t row = (int16_t)(int8_t)r->d[2];         /* 0x0B4CC4 */
    uint16_t w = rd8(m, 0x0041F828u);               /* 0x0B4CC6..0x0B4CC8 */
    uint16_t idx;

    push_long(m, r, r->d[5]);                       /* 0x0B4CBE */
    idx = (uint16_t)((uint16_t)((uint16_t)row * w) + (uint16_t)col); /* 0x0B4CCE..0x0B4CD0 */
    idx = (uint16_t)(idx << 4);                     /* 0x0B4CD2 */
    r->d[1] = set_word(r->d[1], (uint16_t)col);
    r->d[2] = set_word(r->d[2], idx);
    r->a[1] = r->a[4] + (uint32_t)(int32_t)(int16_t)idx; /* 0x0B4CD4..0x0B4CD6 */
    r->d[5] = rd32(m, r->a[7]);                     /* 0x0B4CD8 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0B4CDC rts */
    return 0;
}

/* 0x0B1494 (no capture reaches it yet, not counted) */
static int sub_0B1494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t tbl;
    int16_t dir;
    int8_t c, row;

    push_long(m, r, r->a[1]);                       /* 0x0B1494 movem.l d0/d2/a1,-(a7) */
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[0]);

    if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) {      /* 0x0B1498 */
        tbl = ((rd8(m, a1 + 5u) & 0x01u) != 0u) ? 0x000B1500u : 0x000B150Cu;
    } else {
        tbl = ((rd8(m, a1 + 5u) & 0x01u) == 0u) ? 0x000B1500u : 0x000B150Cu;
    }
    r->a[2] = tbl;

    dir = (int16_t)(int8_t)r->d[0];                 /* 0x0B14C2 */
    r->d[0] = set_word(r->d[0], (uint16_t)dir);
    c = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2)) + (int8_t)rd8(m, a1 + 4u)); /* 0x0B14C4, 0x0B14CC */
    row = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2 + 1)) + (int8_t)rd8(m, a1 + 5u)); /* 0x0B14C8, 0x0B14D0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)c;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)row;

    if ((uint8_t)row < 0x0Fu && row >= 0 && c >= 0 && (uint8_t)c < rd8(m, 0x0041F828u)) { /* 0x0B14D4..0x0B14E8 */
        push_long(m, r, 0x000B14EEu);               /* 0x0B14EA */
        sub_0B4CBE(m, r);
        r->a[2] = r->a[1];                          /* 0x0B14EE */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[2] + 2u); /* 0x0B14F0 */
    } else {
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;  /* 0x0B14F6 */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B14FA */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                  /* 0x0B14FE rts */
    return 0;
}

/* partial 0x0B497A: draw aim guide dots when guide power-up active (captures only hit early-exit checks). */
static int sub_0B497A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2;
    uint16_t m72 = rd16(m, 0x0041F772u);
    uint32_t d0, d1;
    uint16_t cnt1, cnt0, d3w, x, y;
    uint8_t ang, b2;

    if ((rd8(m, 0x0041F838u) & 0x80u) == 0u) {      /* 0x0B497A */
        r->a[7] += 4u;
        return 0;
    }
    if (rd8(m, 0x0040AFE4u) == 0u && m72 != 1u && m72 != 2u) { /* 0x0B4986..0x0B49A0 */
        r->a[7] += 4u;
        return 0;
    }
    if ((rd8(m, a0) & 0x80u) == 0u || (rd8(m, a0) & 0x08u) == 0u) { /* 0x0B49A4..0x0B49B0 */
        r->a[7] += 4u;
        return 0;
    }

    b2 = rd8(m, a0 + 0x10u);                        /* 0x0B49B4 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b2;
    if (b2 != rd8(m, a0 + 0x15u)) {                 /* 0x0B49B8 */
        uint16_t d0w;
        uint32_t d0l;
        wr8(m, a0 + 0x15u, b2);                     /* 0x0B49C0 */
        push_long(m, r, 0x000B49C8u);               /* 0x0B49C4 */
        sub_0B3CC6(m, r);
        d0w = rd16(m, 0x0041F78Cu);                 /* 0x0B49C8 */
        wr16(m, a0 + 0xB8u, d0w);                   /* 0x0B49CE */
        d0l = rd32(m, 0x0041F694u);                 /* 0x0B49D2 */
        r->d[0] = d0l;
        wr32(m, a0 + 0xBCu, d0l);                   /* 0x0B49D8 */
    }
    r->d[0] = set_word(r->d[0], rd16(m, a0 + 0xB8u)); /* 0x0B49DC */
    wr16(m, a0 + 0xBAu, (uint16_t)r->d[0]);         /* 0x0B49E0 */

    push_long(m, r, r->a[4]);                       /* 0x0B49E4 movem.l d0-d4/a0-a4,-(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    ang = rd8(m, a0 + 0x10u);                       /* 0x0B49E8 */
    if ((int8_t)ang >= 0) {                         /* 0x0B49EC */
        int16_t off0 = (int16_t)(int8_t)(0x40u - ang) * 4;
        int16_t off1 = (int16_t)(off0 - 0x100);
        d1 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)off1) | 0x80000000u;
        d0 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)off0);
    } else {
        int16_t off0 = (int16_t)(int8_t)(ang + 0x40u) * 4;
        int16_t off1 = (int16_t)(off0 - 0x100);
        d1 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)off1) | 0x80000000u;
        d0 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)off0) | 0x80000000u;
    }

    a2 = 0x0041CC10u;                               /* 0x0B4A3C */
    wr32(m, a2 + 0x20u, d0);                        /* 0x0B4A42 */
    wr32(m, a2 + 0x28u, 0u);
    wr32(m, a2 + 0x24u, d1);                        /* 0x0B4A4A */
    wr32(m, a2 + 0x2Cu, 0u);
    wr8(m, a2, 0x80u);                              /* 0x0B4A52 */
    wr8(m, a2 + 1u, 0u);
    wr16(m, a2 + 0x0Cu, rd16(m, a0 + 0x0Cu));       /* 0x0B4A5A */
    wr16(m, a2 + 0x0Eu, rd16(m, a0 + 0x0Eu));       /* 0x0B4A60 */
    wr8(m, a0 + 0x88u, 0u);                         /* 0x0B4A66 */
    wr8(m, a0 + 0x89u, 0u);                         /* 0x0B4A6A */

    r->d[0] = d0;
    r->d[1] = 0x0000000Fu;                          /* 0x0B4A6E */
    r->a[1] = 0x0000A65Cu;
    r->a[2] = a2;

    for (cnt1 = 15u; ; cnt1--) {
        push_long(m, r, r->d[1]);                   /* 0x0B4A72 */
        if (rd8(m, a0 + 0x89u) == 0u) {             /* 0x0B4A76 */
            wr8(m, a0 + 0x89u, 1u);                 /* 0x0B4A7C */
            cnt0 = (uint16_t)((rd16(m, 0x0041F84Cu) >> 2) & 0x0Eu); /* 0x0B4A82..0x0B4A8A */
        } else {
            cnt0 = 15u;                             /* 0x0B4A90 */
        }
        r->d[0] = set_word(r->d[0], cnt0);

        for (;;) {
            push_long(m, r, r->a[2]);               /* 0x0B4A94 movem.l d0/a0/a2,-(a7) */
            push_long(m, r, r->a[0]);
            push_long(m, r, r->d[0]);
            r->a[0] = a2;                           /* 0x0B4A98 */
            push_long(m, r, 0x000B4A9Eu);           /* 0x0B4A9A */
            Pb_0B4EBE(m, r);
            push_long(m, r, 0x000B4AA2u);           /* 0x0B4A9E */
            Pb_0B39F8(m, r);
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0B4AA2 */
            r->a[0] = rd32(m, r->a[7] + 4u);
            r->a[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;

            wr16(m, a0 + 0xBAu, (uint16_t)(rd16(m, a0 + 0xBAu) - 1u)); /* 0x0B4AA6 */
            if (rd16(m, a0 + 0xBAu) == 0u) {        /* 0x0B4AAC */
                r->d[1] = rd32(m, r->a[7]);         /* 0x0B4C52 */
                r->a[7] += 4u;
                goto pop_all;
            }
            cnt0 = (uint16_t)(cnt0 - 1u);
            if (cnt0 == 0xFFFFu) {                  /* 0x0B4AB0 dbra d0 */
                r->d[0] = set_word(r->d[0], 0xFFFFu);
                break;
            }
            r->d[0] = set_word(r->d[0], cnt0);
        }

        if (rd8(m, a0 + 0x88u) < 2u) {              /* 0x0B4AB4..0x0B4ABA */
            wr8(m, a0 + 0x88u, (uint8_t)(rd8(m, a0 + 0x88u) + 1u)); /* 0x0B4ABC */
        } else {
            uint8_t c2 = rd8(m, a0 + 2u);
            push_long(m, r, r->a[2]);               /* 0x0B4AC6 movem.l d1/a2,-(a7) */
            push_long(m, r, r->d[1]);
            if (rd16(m, 0x0041F78Cu) != 0x2000u) {  /* 0x0B4ACA */
                if (c2 == 0x21u || c2 == 0x22u) {   /* 0x0B4AD4..0x0B4AE2 */
                    r->a[1] = rd32(m, 0x0041F694u); /* 0x0B4AE4 */
                    r->d[0] &= 0xFFFFFF00u;         /* 0x0B4AEA */
                    for (;;) {
                        push_long(m, r, 0x000B4AF2u); /* 0x0B4AEC */
                        sub_0B1494(m, r);
                        if ((uint8_t)r->d[1] < 9u) { /* 0x0B4AF2 */
                            d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u);
                            goto got_col;
                        }
                        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + 1u);
                        if ((uint8_t)r->d[0] >= 6u) {
                            break;
                        }
                    }
                    if (c2 == 0x21u) {
                        d3w = 0x010Au;              /* 0x0B4B0C */
                        goto got_col;
                    }
                    if (c2 == 0x22u) {
                        d3w = 0x010Fu;              /* 0x0B4B1C */
                        goto got_col;
                    }
                } else {
                    r->a[1] = rd32(m, 0x0041F694u); /* 0x0B4B24 */
                    r->d[0] &= 0xFFFFFF00u;         /* 0x0B4B2A */
                    for (;;) {
                        push_long(m, r, 0x000B4B32u); /* 0x0B4B2C */
                        sub_0B1494(m, r);
                        if ((uint8_t)r->d[1] == c2) { /* 0x0B4B32 */
                            d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u);
                            goto got_col;
                        }
                        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + 1u);
                        if ((uint8_t)r->d[0] >= 6u) {
                            break;
                        }
                    }
                }
            }
            if (c2 == 0x21u) {                      /* 0x0B4B44..0x0B4B60 */
                d3w = 0x010Au;
            } else if (c2 == 0x22u) {
                d3w = 0x010Fu;
            } else {
                d3w = (uint16_t)((int16_t)(int8_t)(c2 - 1u) + 0x0108u); /* 0x0B4B64..0x0B4B6C */
            }
got_col:
            r->d[3] = set_word(r->d[3], d3w);
            r->d[1] = rd32(m, r->a[7] + 0u);        /* 0x0B4B80 */
            r->a[2] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;

            x = (uint16_t)(rd16(m, a2 + 0x0Cu) + rd16(m, 0x0041F784u) + 6u); /* 0x0B4B84..0x0B4B8E */
            y = (uint16_t)(rd16(m, a2 + 0x0Eu) + rd16(m, 0x0041F786u) + 6u); /* 0x0B4B92..0x0B4B9C */
            r->d[1] = set_word(r->d[1], x);
            r->d[2] = set_word(r->d[2], y);
            push_word(m, r, 0u);                    /* 0x0B4BA0 */
            push_word(m, r, d3w);                   /* 0x0B4BA4 */
            push_word(m, r, y);                     /* 0x0B4BA6 */
            push_word(m, r, x);                     /* 0x0B4BA8 */
            push_word(m, r, 0u);                    /* 0x0B4BAA */
            push_long(m, r, 0x0001C93Eu);           /* 0x0B4BAE */
            push_long(m, r, 0x000B4BBAu);           /* 0x0B4BB4 */
            Pb_002A70(m, r);
            r->a[7] += 14u;                         /* 0x0B4BBA */
        }

        r->d[1] = rd32(m, r->a[7]);                 /* 0x0B4BBE */
        r->a[7] += 4u;
        if (cnt1 == 0u) {                           /* 0x0B4BC2 dbra d1 */
            r->d[1] = set_word(r->d[1], 0xFFFFu);
            break;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)(cnt1 - 1u));
    }

pop_all:
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B4BC6 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[1] = rd32(m, r->a[7] + 24u);
    r->a[2] = rd32(m, r->a[7] + 28u);
    r->a[3] = rd32(m, r->a[7] + 32u);
    r->a[4] = rd32(m, r->a[7] + 36u);
    r->a[7] += 40u;
    r->a[7] += 4u;                                  /* 0x0B4BCA rts */
    return 0;
}

/* partial 0x0A8F18: run non-1/2 branch 0x0A8F2C..0x0A8F76 (delegating st==1/2 to Pb_0A8F18). */
static int sub_0A8F18(const f3mem_t *m, f3regs_t *r)
{
    uint16_t st = rd16(m, 0x0041F772u);
    int rc;

    if (st == 1u || st == 2u) {                     /* 0x0A8F18..0x0A8F2A (no capture reaches it yet, not counted) */
        return Pb_0A8F18(m, r);
    }

    push_long(m, r, 0x000A8F30u);                   /* 0x0A8F2C bsr.w $a9216 */
    if ((rc = Pb_0A9216(m, r)) < 0) return rc;

    push_long(m, r, 0x000A8F36u);                   /* 0x0A8F30 jsr $acfda.l */
    if ((rc = Pb_0ACFDA(m, r)) < 0) return rc;

    push_long(m, r, 0x000A8F3Au);                   /* 0x0A8F36 bsr.w $ad0ec */
    if ((rc = Pb_0AD0EC(m, r)) < 0) return rc;

    push_long(m, r, 0x000A8F40u);                   /* 0x0A8F3A jsr $abce6.l */
    if ((rc = Pb_0ABCE6(m, r)) < 0) return rc;

    push_long(m, r, 0x000A8F46u);                   /* 0x0A8F40 jsr $b497a.l */
    if ((rc = sub_0B497A(m, r)) < 0) return rc;

    push_long(m, r, 0x000A8F4Cu);                   /* 0x0A8F46 jsr $abdae.l */
    if ((rc = Pb_0ABDAE(m, r)) < 0) return rc;

    push_long(m, r, 0x000A8F52u);                   /* 0x0A8F4C jsr $acd18.l */
    if ((rc = Pb_0ACD18(m, r)) < 0) return rc;

    push_long(m, r, 0x000A8F58u);                   /* 0x0A8F52 jsr $acfb6.l */
    if ((rc = Pb_0ACFB6(m, r)) < 0) return rc;

    push_long(m, r, 0x000A8F5Eu);                   /* 0x0A8F58 jsr $ad2d4.l */
    if ((rc = Pb_0AD2D4(m, r)) < 0) return rc;

    push_long(m, r, 0x000A8F64u);                   /* 0x0A8F5E jsr $abbf2.l */
    if ((rc = Pb_0ABBF2(m, r)) < 0) return rc;

    push_long(m, r, 0x000A8F6Au);                   /* 0x0A8F64 jsr $ad526.l */
    if ((rc = Pb_0AD526(m, r)) < 0) return rc;

    push_long(m, r, 0x000A8F70u);                   /* 0x0A8F6A jsr $afa34.l */
    if ((rc = Pb_0AFA34(m, r)) < 0) return rc;

    push_long(m, r, 0x000A8F76u);                   /* 0x0A8F70 jsr $a9f80.l */
    if ((rc = Pb_0A9F80(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x0A8F76 rts */
    return 0;
}

/* ROM 0x0A842A: select P1 (0x0A8436) or P2 (0x0A8474) state save based on 0x41F85E == 1. */
static int sub_0A842A(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A842A..0x0A8432 */
        return Pb_0A8436(m, r);                     /* fall through to 0x0A8436 */
    }
    return Pb_0A8474(m, r);                         /* 0x0A8432 bne.w $a8474 */
}

/* partial 0x0A9326: resolve ASCII character D0.b in font D1.b (0..4) to sprite pointer A1. */
static int sub_0A9326(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d1b = (uint8_t)(r->d[1] & 0xFFu);
    uint8_t d0b = (uint8_t)(r->d[0] & 0xFFu);
    int16_t d1w, d0w;
    uint32_t tbl;

    if (d1b >= 5u) {                                /* 0x0A9326..0x0A932A */
        r->a[1] = 0x00017E24u;                      /* 0x0A940C */
        r->a[7] += 4u;
        return 0;
    }
    d1w = (int16_t)(int8_t)d1b;                     /* 0x0A932E */
    r->d[1] = set_word(r->d[1], (uint16_t)d1w);
    tbl = rd32(m, 0x000A9414u + (uint32_t)((int32_t)d1w * 4)); /* 0x0A9330 */
    r->a[1] = tbl;

    if (d1b == 3u) {
        d0b = (uint8_t)(d0b - 0x30u);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b >= 0x0Au) {
            r->a[1] = 0x00017E24u;
            r->a[7] += 4u;
            return 0;
        }
    } else if (d0b >= 0x30u && d0b < 0x3Au) {
        d0b = (uint8_t)(d0b - 0x30u);
    } else if (d0b >= 0x41u && d0b < 0x5Bu) {
        d0b = (uint8_t)(d0b - 0x41u + 0x0Au);
    } else if (d0b == 0x2Eu) {
        d0b = 0x25u;
    } else if (d0b == 0x2Cu) {
        d0b = 0x24u;
    } else if (d0b == 0x26u) {
        d0b = 0x26u;
    } else if (d0b == 0x3Cu && d1b != 0u) {
        d0b = 0x27u;
    } else if (d0b == 0x27u && d1b == 0u) {
        d0b = 0x27u;
    } else if (d0b == 0x22u) {
        d0b = 0x27u;
    } else if (d0b == 0x2Du) {
        d0b = 0x2Au;
    } else if (d0b == 0x28u) {
        d0b = 0x28u;
    } else if (d0b == 0x29u) {
        d0b = 0x29u;
    } else {
        r->a[1] = 0x00017E24u;
        r->a[7] += 4u;
        return 0;
    }

    d0w = (int16_t)(int8_t)d0b;                     /* 0x0A9404 */
    r->d[0] = set_word(r->d[0], (uint16_t)d0w);
    r->a[1] = rd32(m, tbl + (uint32_t)((int32_t)d0w * 4)); /* 0x0A9406 */
    r->a[7] += 4u;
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

        ch = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu));
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            r->a[1] = rd32(m, r->a[7]);
            r->a[7] = sp + 4u;
            return 0;
        }

        if (ch == 0x20u) {
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
        } else {
            r->d[1] &= 0xFFFFFF00u;
            push_long(m, r, r->d[0]);
            push_long(m, r, 0x000A9C90u);
            sub_0A9326(m, r);
            r->d[0] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            d3b = (uint8_t)(r->d[0] & 0xFFu);
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;

            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;

            if (d3b == 0x29u) {
                r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) - 4u));
            }

            push_word(m, r, 0x0000u);
            push_word(m, r, 0x0127u);
            push_word(m, r, (uint16_t)(r->d[2] & 0xFFFFu));
            push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu));
            push_word(m, r, 0x0000u);
            push_long(m, r, r->a[1]);
            push_long(m, r, 0x000A9CBCu);
            Pb_002A70(m, r);
            r->a[7] += 14u;
        }

        r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) + 8u));
        r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 1u));
        r->a[1] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
}

/* partial 0x0AB082: shared prompt text body for 0x0AB07E (P1) and 0x0AB078 (P2). */
static int sub_0AB082(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w72 = rd16(m, 0x0041F772u);
    uint16_t w6c = rd16(m, 0x0041F76Cu);
    uint8_t b4c = rd8(m, 0x0041F84Cu);

    if (rd8(m, 0x0040796Fu) == 0u
        && rd8(m, 0x0040AFE5u) == 0u
        && rd8(m, 0x0040AFE4u) == 0u
        && w72 != 0x000Au) {
        r->a[7] += 4u;
        return 0;
    }

    r->d[2] = set_word(r->d[2], 0u);
    if (w6c == 8u) {
        if (rd16(m, 0x00405BE0u) != 0u) {
            if ((b4c & 0x20u) == 0u) {
                r->a[7] += 4u;
                return 0;
            }
            r->a[1] = 0x000AB13Cu;
            return sub_0A9C68(m, r);
        }
    } else if (w72 == 1u || w72 == 2u) {
        /* fall through to 0AB0F0 */
    } else if (w72 == 0x0Au) {
        if ((b4c & 0x20u) == 0u) {
            r->a[1] = 0x000AB130u;
        }
        return sub_0A9C68(m, r);
    } else {
        if (rd16(m, 0x00405BE0u) != 0u) {
            if ((b4c & 0x20u) == 0u) {
                r->a[7] += 4u;
                return 0;
            }
            r->a[1] = 0x000AB13Cu;
            return sub_0A9C68(m, r);
        }
    }

    if ((b4c & 0x20u) == 0u) {
        r->a[1] = 0x000AB126u;
    }
    return sub_0A9C68(m, r);
}

/* ROM 0x0AADEC: draw HUD status/prompts for P1 and P2 (including 0x40AFE4 == 0 paths). */
static int sub_0AADEC(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    if (rd8(m, 0x0040AFE4u) != 0u) {                /* 0x0AADF0: delegate covered branch to Pb_0AADEC */
        return Pb_0AADEC(m, r);
    }

    r->a[7] -= 8u;                                  /* 0x0AADEC movem.l a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    if (rd16(m, 0x0041F76Cu) != 2u) {               /* 0x0AADF8..0x0AAE00 */
        push_long(m, r, 0x000AAE06u);               /* 0x0AAE02 bsr.w $ab1a0 */
        if ((rc = Pb_0AB1A0(m, r)) < 0) return rc;
    } else {
        if (rd8(m, 0x0040AFE5u) == 0u) {            /* 0x0AAE08..0x0AAE0E */
            push_long(m, r, 0x000AAE14u);           /* 0x0AAE10 bsr.w $ab84c */
            if ((rc = Pb_0AB84C(m, r)) < 0) return rc;
        }
        push_long(m, r, 0x000AAE18u);               /* 0x0AAE14 bsr.w $abaa4 */
        if ((rc = Pb_0ABAA4(m, r)) < 0) return rc;
    }

    /* 0x0AAE18: P1 HUD */
    if (rd8(m, 0x0040AFE5u) == 0u) {                /* 0x0AAE18..0x0AAE26 (0x40AFE4 is 0) */
        r->d[0] = set_word(r->d[0], 0u);            /* 0x0AAE28 */
        push_long(m, r, r->a[0]);                   /* 0x0AAE2C */
        push_long(m, r, 0x000AAE36u);               /* 0x0AAE30 */
        if ((rc = Pb_08D1D2(m, r)) < 0) return rc;
        r->a[1] = r->a[0];                          /* 0x0AAE36 */
        r->a[0] = rd32(m, r->a[7]);                 /* 0x0AAE38 */
        r->a[7] += 4u;
        r->d[0] = r->a[1];                          /* 0x0AAE3C */
        if (r->d[0] != 0u) {                        /* 0x0AAE3E..0x0AAE40 */
            r->d[1] = set_word(r->d[1], 8u);        /* 0x0AAE42 -> 0x0AB07E */
            push_long(m, r, 0x000AAE46u);
            if ((rc = sub_0AB082(m, r)) < 0) return rc;
            goto p2_side;
        }
        if (rd8(m, 0x0041F85Eu) == 3u || rd8(m, 0x0041F85Eu) == 1u) { /* 0x0AAE4A..0x0AAE5E */
            if (rd16(m, 0x0041F772u) == 0x000Au) {  /* 0x0AAEE6 */
                push_long(m, r, 0x000AAEF8u + 4u);
                if ((rc = Pb_0AB20E(m, r)) < 0) return rc;
            } else {
                push_long(m, r, 0x000AAEF6u);       /* 0x0AAEF2 */
                if ((rc = Pb_0AAFF0(m, r)) < 0) return rc;
            }
            goto p2_side;
        }
        if (rd8(m, 0x0040796Fu) == 0u) {            /* 0x0AAE62 */
            if (rd16(m, 0x0041F772u) != 0x000Au) {  /* 0x0AAE7E */
                goto p2_side;
            }
            push_long(m, r, 0x000AAE90u);           /* 0x0AAE8A */
            if ((rc = Pb_0027E2(m, r)) < 0) return rc;
            if ((uint8_t)r->d[0] != 0u) {           /* 0x0AAE90 */
                if ((rd8(m, 0x0041F84Cu) & 0x20u) != 0u) { /* 0x0AAED0 */
                    r->d[1] = set_word(r->d[1], 8u);
                    r->d[2] = set_word(r->d[2], 0u);
                    r->a[1] = 0x000AB068u;
                    push_long(m, r, 0x000AAEDEu);
                    sub_0A9C68(m, r);
                    goto p2_side;
                }
            } else if ((rd8(m, 0x0041F84Cu) & 0x20u) != 0u) { /* 0x0AAEC0 */
                r->d[1] = set_word(r->d[1], 8u);
                r->d[2] = set_word(r->d[2], 0u);
                r->a[1] = 0x000AB044u;
                push_long(m, r, 0x000AAECEu);
                sub_0A9C68(m, r);
                goto p2_side;
            }
            r->d[1] = set_word(r->d[1], 8u);        /* 0x0AAEE0 -> 0x0AB148 */
            r->d[2] = set_word(r->d[2], 0u);
            r->a[1] = 0x000AB15Au;
            push_long(m, r, 0x000AAEE4u);
            sub_0A9C68(m, r);
            goto p2_side;
        }
    }

    /* 0x0AAE96: P1 active */
    r->d[0] = set_word(r->d[0], 0u);
    push_long(m, r, r->a[0]);
    push_long(m, r, 0x000AAEA4u);
    if ((rc = Pb_08D1D2(m, r)) < 0) return rc;
    r->a[1] = r->a[0];
    r->a[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[0] = r->a[1];
    if (r->d[0] != 0u) {
        r->d[1] = set_word(r->d[1], 8u);
        push_long(m, r, 0x000AAEB4u);
        if ((rc = sub_0AB082(m, r)) < 0) return rc;
    } else {
        push_long(m, r, 0x000AAEBCu);
        if ((rc = Pb_0027E2(m, r)) < 0) return rc;
        if ((uint8_t)r->d[0] != 0u && (rd8(m, 0x0041F84Cu) & 0x20u) != 0u) {
            r->d[1] = set_word(r->d[1], 8u);
            r->d[2] = set_word(r->d[2], 0u);
            r->a[1] = 0x000AB068u;
            push_long(m, r, 0x000AAEDEu);
            sub_0A9C68(m, r);
        } else if ((uint8_t)r->d[0] == 0u && (rd8(m, 0x0041F84Cu) & 0x20u) != 0u) {
            r->d[1] = set_word(r->d[1], 8u);
            r->d[2] = set_word(r->d[2], 0u);
            r->a[1] = 0x000AB044u;
            push_long(m, r, 0x000AAECEu);
            sub_0A9C68(m, r);
        } else {
            r->d[1] = set_word(r->d[1], 8u);
            r->d[2] = set_word(r->d[2], 0u);
            r->a[1] = 0x000AB15Au;
            push_long(m, r, 0x000AAEE4u);
            sub_0A9C68(m, r);
        }
    }

p2_side:
    if (rd8(m, 0x0040796Au) != 0u) {                /* 0x0AAEFC..0x0AAF02 */
        if (rd8(m, 0x0040AFE5u) == 0u) {            /* 0x0AAF06..0x0AAF14 (0x40AFE4 is 0) */
            r->d[0] = set_word(r->d[0], 1u);        /* 0x0AAF16 */
            push_long(m, r, r->a[0]);
            push_long(m, r, 0x000AAF24u);
            if ((rc = Pb_08D1D2(m, r)) < 0) return rc;
            r->a[1] = r->a[0];
            r->a[0] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            r->d[0] = r->a[1];
            if (r->d[0] != 0u) {                    /* 0x0AAF2C */
                r->d[1] = set_word(r->d[1], 0xD0u); /* 0x0AAF30 -> 0x0AB078 */
                push_long(m, r, 0x000AAF34u);
                if ((rc = sub_0AB082(m, r)) < 0) return rc;
                goto done;
            }
            if (rd8(m, 0x0041F85Eu) == 3u || rd8(m, 0x0041F85Eu) == 2u) { /* 0x0AAF38..0x0AAF4C */
                if (rd16(m, 0x0041F772u) == 0x000Au) { /* 0x0AAFD4 */
                    push_long(m, r, 0x000AAFEAu);
                    if ((rc = Pb_0AB208(m, r)) < 0) return rc;
                } else {
                    push_long(m, r, 0x000AAFE4u);   /* 0x0AAFE0 */
                    if ((rc = Pb_0AB164(m, r)) < 0) return rc;
                }
                goto done;
            }
            if (rd8(m, 0x0040796Fu) == 0u) {        /* 0x0AAF50 */
                if (rd16(m, 0x0041F772u) != 0x000Au) {
                    goto done;
                }
                push_long(m, r, 0x000AAF7Eu);       /* 0x0AAF78 */
                if ((rc = Pb_0027E2(m, r)) < 0) return rc;
                if ((uint8_t)r->d[0] != 0u) {
                    if ((rd8(m, 0x0041F84Cu) & 0x20u) != 0u) {
                        push_long(m, r, 0x000AAFCCu); /* 0x0AAFC8 */
                        if ((rc = Pb_0AB050(m, r)) < 0) return rc;
                        goto done;
                    }
                } else if ((rd8(m, 0x0041F84Cu) & 0x20u) != 0u) {
                    push_long(m, r, 0x000AAFBCu);   /* 0x0AAFB8 */
                    if ((rc = Pb_0AB02C(m, r)) < 0) return rc;
                    goto done;
                }
                push_long(m, r, 0x000AAFD2u);       /* 0x0AAFCE */
                if ((rc = Pb_0AB142(m, r)) < 0) return rc;
                goto done;
            }
        }

        /* 0x0AAF84: P2 active */
        r->d[0] = set_word(r->d[0], 1u);
        push_long(m, r, r->a[0]);
        push_long(m, r, 0x000AAF92u);
        if ((rc = Pb_08D1D2(m, r)) < 0) return rc;
        r->a[1] = r->a[0];
        r->a[0] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->d[0] = r->a[1];
        if (r->d[0] != 0u) {
            r->d[1] = set_word(r->d[1], 0xD0u);
            push_long(m, r, 0x000AAFA2u);
            if ((rc = sub_0AB082(m, r)) < 0) return rc;
        } else {
            push_long(m, r, 0x000AAFAAu);
            if ((rc = Pb_0027E2(m, r)) < 0) return rc;
            if ((uint8_t)r->d[0] != 0u && (rd8(m, 0x0041F84Cu) & 0x20u) != 0u) {
                push_long(m, r, 0x000AAFCCu);
                if ((rc = Pb_0AB050(m, r)) < 0) return rc;
            } else if ((uint8_t)r->d[0] == 0u && (rd8(m, 0x0041F84Cu) & 0x20u) != 0u) {
                push_long(m, r, 0x000AAFBCu);
                if ((rc = Pb_0AB02C(m, r)) < 0) return rc;
            } else {
                push_long(m, r, 0x000AAFD2u);
                if ((rc = Pb_0AB142(m, r)) < 0) return rc;
            }
        }
    }

done:
    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0AAFEA movem.l (a7)+,a0-a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x0AAFEE rts */
    return 0;
}

int Pb_0A1166(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    wr16(m, 0x0041F774u, 0u);                       /* 0x0A1166 clr.w $41f774.l */
    wr16(m, 0x0041F772u, 4u);                       /* 0x0A116C move.w #$4, $41f772.l */

    push_long(m, r, 0x000A117Au);                   /* 0x0A1174 jsr $a81dc.l */
    if ((rc = sub_0A81DC(m, r)) < 0) return rc;

    push_long(m, r, 0x000A1180u);                   /* 0x0A117A jsr $afea6.l */
    if ((rc = Pb_0AFEA6(m, r)) < 0) return rc;

    push_long(m, r, 0x000A1186u);                   /* 0x0A1180 jsr $b5062.l */
    if ((rc = sub_0B5062(m, r)) < 0) return rc;

    push_long(m, r, 0x000A118Cu);                   /* 0x0A1186 jsr $b2362.l */
    if ((rc = Pb_0B2362(m, r)) < 0) return rc;

    push_long(m, r, 0x000A1192u);                   /* 0x0A118C jsr $a8f18.l */
    if ((rc = sub_0A8F18(m, r)) < 0) return rc;

    push_long(m, r, 0x000A1198u);                   /* 0x0A1192 jsr $b462e.l */
    if ((rc = Pb_0B462E(m, r)) < 0) return rc;

    push_long(m, r, 0x000A119Eu);                   /* 0x0A1198 jsr $a842a.l */
    if ((rc = sub_0A842A(m, r)) < 0) return rc;

    push_long(m, r, 0x000A11A4u);                   /* 0x0A119E jsr $aa012.l */
    if ((rc = Pb_0AA012(m, r)) < 0) return rc;

    push_long(m, r, 0x000A11AAu);                   /* 0x0A11A4 jsr $aadec.l */
    if ((rc = sub_0AADEC(m, r)) < 0) return rc;

    push_long(m, r, 0x000A11AEu);                   /* 0x0A11AA bsr.w $a2d66 */
    if ((rc = Pb_0A2D66(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x0A11AE rts */
    return 0;
}
