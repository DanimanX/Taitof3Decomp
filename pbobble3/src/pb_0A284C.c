/* ROM 0x0A284C: play character sound for player 1 (0x413410) via 0x0A2BC2, reset continue flags to state 0x1A, and run frame update 0x0A2B0C. */
#include "pb_auto.h"

/* partial 0x0B3CC6: look up aim-guide target cell and wall table for angle a0+0x10 */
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

/* partial 0x0B4EBE: advance fixed-point velocity of guide particle A0 */
static int sub_0B4EBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0, d1;

    d0 = rd32(m, a0 + 0x20u) & 0x7FFFFFFFu;         /* 0x0B4EC8 / 0x0B4EEC */
    d1 = rd32(m, a0 + 0x28u) + d0;
    wr32(m, a0 + 0x28u, d1 & 0xFFFFu);
    if ((rd8(m, a0 + 0x20u) & 0x80u) == 0u) {       /* 0x0B4EBE */
        wr16(m, a0 + 0x0Cu, (uint16_t)(rd16(m, a0 + 0x0Cu) + (uint16_t)(d1 >> 16)));
    } else {
        wr16(m, a0 + 0x0Cu, (uint16_t)(rd16(m, a0 + 0x0Cu) - (uint16_t)(d1 >> 16)));
    }

    d0 = rd32(m, a0 + 0x24u) & 0x7FFFFFFFu;         /* 0x0B4F0E */
    d1 = rd32(m, a0 + 0x2Cu) + d0;
    wr32(m, a0 + 0x2Cu, d1 & 0xFFFFu);
    if ((rd8(m, a0 + 0x24u) & 0x80u) == 0u) {
        wr16(m, a0 + 0x0Eu, (uint16_t)(rd16(m, a0 + 0x0Eu) + (uint16_t)(d1 >> 16)));
    } else {
        wr16(m, a0 + 0x0Eu, (uint16_t)(rd16(m, a0 + 0x0Eu) - (uint16_t)(d1 >> 16)));
    }

    r->d[0] = d0 & 0xFFFFu;
    r->d[1] = (d1 >> 16) | (d1 << 16);
    r->a[7] += 4u;                                  /* 0x0B4F5E rts */
    return 0;
}

/* partial 0x0B39F8: bounce guide particle A0 off playfield walls and ceiling */
static int sub_0B39F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0w, d1w = 0u;
    int16_t x, y, lim;

    if ((rd8(m, a0 + 0x20u) & 0x80u) == 0u) {       /* 0x0B39FA */
        d0w = (uint16_t)((rd8(m, 0x0041F828u) << 4) - 0x0018u); /* 0x0B3A04..0x0B3A0E */
        x = (int16_t)rd16(m, a0 + 0x0Cu);
        if ((int16_t)d0w < x) {                     /* 0x0B3A12..0x0B3A16 */
            wr16(m, a0 + 0x0Cu, d0w);
            wr8(m, a0 + 0x20u, (uint8_t)(rd8(m, a0 + 0x20u) ^ 0x80u));
            d1w = 1u;
        }
    } else {
        d0w = 8u;                                   /* 0x0B3A1C */
        x = (int16_t)rd16(m, a0 + 0x0Cu);
        if ((int16_t)d0w > x) {                     /* 0x0B3A20..0x0B3A24 */
            wr16(m, a0 + 0x0Cu, d0w);
            wr8(m, a0 + 0x20u, (uint8_t)(rd8(m, a0 + 0x20u) ^ 0x80u));
            d1w = 1u;
        }
    }

    d0w = 0x000Eu;                                  /* 0x0B3A34 */
    if (rd16(m, 0x0041F76Eu) != 0u && rd16(m, 0x0041F76Eu) != 1u) {
        d0w = (uint16_t)(d0w - 8u);
    }
    if ((rd8(m, a0 + 0x24u) & 0x80u) != 0u) {       /* 0x0B3A50 */
        y = (int16_t)rd16(m, a0 + 0x0Eu);
        if ((int16_t)d0w > y) {                     /* 0x0B3A5A..0x0B3A5E */
            wr16(m, a0 + 0x0Eu, d0w);
            wr8(m, a0 + 0x24u, (uint8_t)(rd8(m, a0 + 0x24u) ^ 0x80u));
            d1w = 2u;
        }
    } else {
        d0w = (uint16_t)(d0w + 0x00E0u);            /* 0x0B3A70 */
        lim = (int16_t)d0w;
        y = (int16_t)rd16(m, a0 + 0x0Eu);
        if ((uint16_t)lim < (uint16_t)y) {          /* 0x0B3A74..0x0B3A78 bcc */
            wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x80u));
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                  /* 0x0B3A7E rts */
    return 0;
}

/* partial 0x0B4CBE: compute cell pointer A1 = A4 + (col + row * width) * 16 */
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

/* partial 0x0B1494: look up neighbor cell color D1.b in direction D0.b around A1 */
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

/* partial 0x0B497A: draw aim guide dots when guide power-up active */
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
            sub_0B4EBE(m, r);
            push_long(m, r, 0x000B4AA2u);           /* 0x0B4A9E */
            sub_0B39F8(m, r);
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
                        d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u);
                        goto got_col;
                    }
                    if (c2 == 0x22u) {
                        d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u);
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
            if (c2 == 0x21u || c2 == 0x22u) {       /* 0x0B4B44..0x0B4B60 */
                d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u);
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

/* 0x0ACFDA P2 helper (workaround for pbobble3/src/pb_0ACFDA.c:191 passing flip=1 instead of 0 on 0x0AD22A/0x0AD2BE). */
static int sub_0ACFDA_ae008(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0, d1;

    r->a[7] -= 16u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);

    d0 = (uint16_t)(r->d[0] + rd16(m, 0x0041F784u));
    d1 = (uint16_t)(r->d[1] + rd16(m, 0x0041F786u));
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, (uint16_t)r->d[3]);
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, d1);
    push_word(m, r, d0);
    push_word(m, r, 0u);
    push_long(m, r, r->a[1]);
    push_long(m, r, 0x000AE02Cu);
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 14u;

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_ae0be(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4));
    uint16_t d2w = rd16(m, a1);

    r->d[2] = (d2w == 0xFFFFu)
        ? (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u)
        : set_word(r->d[2], d2w);
    r->a[1] = rd32(m, a1 + 4u);
    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_ae092(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4));
    uint16_t d2w = rd16(m, a1);

    r->d[2] = (d2w == 0xFFFFu)
        ? (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u)
        : set_word(r->d[2], d2w);
    r->a[1] = rd32(m, a1 + 4u + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[3] * 4));
    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_flip(const f3mem_t *m, f3regs_t *r, uint8_t flip, uint32_t ret_addr)
{
    push_long(m, r, r->d[3]);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | flip;
    push_long(m, r, ret_addr);
    if (sub_0ACFDA_ae008(m, r) < 0) return -1;
    r->d[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_p2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t mode = rd16(m, 0x0041F76Cu);
    uint16_t d0w, d2w;
    uint8_t d3b;
    uint32_t a2;

    r->a[7] -= 20u;
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    /* 0x0ACFF4 */
    push_long(m, r, 0x000ACFE2u);
    r->d[0] = set_word(r->d[0], 0x0008u);
    r->d[1] = set_word(r->d[1], 0x009Du);
    r->d[2] = set_word(r->d[2], (rd16(m, 0x0041F76Eu) == 1u) ? 0x002Bu : 0x001Bu);
    push_long(m, r, 0x000AD014u);
    sub_0ACFDA_ae0be(m, r);
    push_long(m, r, 0x000AD01Au);
    if (sub_0ACFDA_flip(m, r, 0u, 0x000ADFEAu) < 0) return -1;
    r->a[7] += 4u;

    /* 0x0AD01C (P2: 41F83E bit 7 set) */
    push_long(m, r, 0x000ACFE6u);
    a2 = 0x000AD0BAu + (uint32_t)(int32_t)(int16_t)(((mode == 2u || mode == 3u) ? rd16(m, 0x0041F77Cu) : rd16(m, 0x0041F782u)) << 3);
    r->a[2] = a2;
    d3b = (uint8_t)(rd8(m, a0 + 0x10u) + 0x40u);
    while (d3b >= 9u) d3b = (uint8_t)(d3b - 9u);
    r->d[3] = set_word(r->d[3], (uint16_t)(int16_t)(int8_t)d3b);
    r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a2 + 6u) + 1u));
    push_long(m, r, 0x000AD09Cu);
    sub_0ACFDA_ae092(m, r);
    d0w = rd16(m, a2 + 2u);
    if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x0048u);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 4u));
    push_long(m, r, 0x000AD0B8u);
    if (sub_0ACFDA_flip(m, r, 1u, 0x000ADFFEu) < 0) return -1;
    r->a[7] += 4u;

    /* 0x0AD1AC (P2: 41F83E bit 7 set -> jsr $adfe2, flip = 0) */
    push_long(m, r, 0x000ACFEAu);
    a2 = 0x000AD232u + (uint32_t)(int32_t)(int16_t)(((mode == 2u || mode == 3u) ? rd16(m, 0x0041F77Cu) : rd16(m, 0x0041F782u)) << 1);
    r->a[2] = a2;
    d0w = 0x0014u;
    if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x0048u);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], 0x00AEu);
    d2w = (uint16_t)(rd16(m, a2) + 1u);
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, 0x000AD22Au);
    sub_0ACFDA_ae0be(m, r);
    push_long(m, r, 0x000AD230u);
    if (sub_0ACFDA_flip(m, r, 0u, 0x000ADFEAu) < 0) return -1;
    r->a[7] += 4u;

    /* 0x0AD240 (P2: 41F83E bit 7 set -> jsr $adfe2, flip = 0) */
    push_long(m, r, 0x000ACFEEu);
    a2 = 0x000AD2C6u + (uint32_t)(int32_t)(int16_t)(((mode == 2u || mode == 3u) ? rd16(m, 0x0041F77Cu) : rd16(m, 0x0041F782u)) << 1);
    r->a[2] = a2;
    d0w = 0x0018u;
    if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x0048u);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], 0x00C6u);
    d2w = (uint16_t)(rd16(m, a2) + 1u);
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, 0x000AD2BEu);
    sub_0ACFDA_ae0be(m, r);
    push_long(m, r, 0x000AD2C4u);
    if (sub_0ACFDA_flip(m, r, 0u, 0x000ADFEAu) < 0) return -1;
    r->a[7] += 4u;

    r->a[0] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;
    return 0;
}

/* 0x0A8F2C (branch of 0x0A8F18 when 0x41F772 != 1 && != 2; Pb_0A8F18 returns -1 there). */
static int sub_0A8F2C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x000A8F30u); if ((rc = Pb_0A9216(m, r)) < 0) return rc; /* 0x0A8F2C */
    push_long(m, r, 0x000A8F36u);
    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
        if ((rc = Pb_0ACFDA(m, r)) < 0) return rc; /* 0x0A8F30 */
    } else {
        if ((rc = sub_0ACFDA_p2(m, r)) < 0) return rc; /* 0x0A8F30 */
    }
    push_long(m, r, 0x000A8F3Au); if ((rc = Pb_0AD0EC(m, r)) < 0) return rc; /* 0x0A8F36 */
    push_long(m, r, 0x000A8F40u); if ((rc = Pb_0ABCE6(m, r)) < 0) return rc; /* 0x0A8F3A */
    push_long(m, r, 0x000A8F46u); if ((rc = sub_0B497A(m, r)) < 0) return rc; /* 0x0A8F40 */
    push_long(m, r, 0x000A8F4Cu); if ((rc = Pb_0ABDAE(m, r)) < 0) return rc; /* 0x0A8F46 */
    push_long(m, r, 0x000A8F52u); if ((rc = Pb_0ACD18(m, r)) < 0) return rc; /* 0x0A8F4C */
    push_long(m, r, 0x000A8F58u); if ((rc = Pb_0ACFB6(m, r)) < 0) return rc; /* 0x0A8F52 */
    push_long(m, r, 0x000A8F5Eu); if ((rc = Pb_0AD2D4(m, r)) < 0) return rc; /* 0x0A8F58 */
    push_long(m, r, 0x000A8F64u); if ((rc = Pb_0ABBF2(m, r)) < 0) return rc; /* 0x0A8F5E */
    push_long(m, r, 0x000A8F6Au); if ((rc = Pb_0AD526(m, r)) < 0) return rc; /* 0x0A8F64 */
    push_long(m, r, 0x000A8F70u); if ((rc = Pb_0AFA34(m, r)) < 0) return rc; /* 0x0A8F6A */
    push_long(m, r, 0x000A8F76u); if ((rc = Pb_0A9F80(m, r)) < 0) return rc; /* 0x0A8F70 */
    r->a[7] += 4u;                                  /* 0x0A8F76 rts */
    return 0;
}

int Pb_0A284C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->a[0] = 0x00413410u;                          /* 0x0A284C lea.l $413410.l, a0 */
    push_long(m, r, 0x000A2856u);                   /* 0x0A2852 bsr.w $a2bc2 */
    if ((rc = Pb_0A2BC2(m, r)) < 0) {
        return rc;
    }

    wr8(m, 0x0041F875u, 1u);                        /* 0x0A2828 move.b #$1, $41f875.l */
    wr8(m, 0x00407B90u, 0u);                        /* 0x0A2830 clr.b $407b90.l */
    wr16(m, 0x0041F7DAu, 0u);                       /* 0x0A2836 clr.w $41f7da.l */
    wr16(m, 0x0041F772u, 0x001Au);                  /* 0x0A283C move.w #$1a, $41f772.l */

    /* 0x0A2844 bra.w $a2b0c */
    push_long(m, r, 0x000A2B12u); if ((rc = Pb_0A905C(m, r)) < 0) return rc; /* 0x0A2B0C */
    push_long(m, r, 0x000A2B18u); if ((rc = Pb_0A81E8(m, r)) < 0) return rc; /* 0x0A2B12 */
    push_long(m, r, 0x000A2B1Eu); if ((rc = Pb_0AFEA6(m, r)) < 0) return rc; /* 0x0A2B18 */
    push_long(m, r, 0x000A2B24u); if ((rc = Pb_0B5072(m, r)) < 0) return rc; /* 0x0A2B1E */
    push_long(m, r, 0x000A2B2Au); if ((rc = Pb_0B2362(m, r)) < 0) return rc; /* 0x0A2B24 */
    push_long(m, r, 0x000A2B30u); if ((rc = sub_0A8F2C(m, r)) < 0) return rc; /* 0x0A2B2A jsr $a8f18.l (0x41F772 == 0x1A) */
    push_long(m, r, 0x000A2B36u); if ((rc = Pb_0B462E(m, r)) < 0) return rc; /* 0x0A2B30 */
    push_long(m, r, 0x000A2B3Cu); if ((rc = Pb_0A8436(m, r)) < 0) return rc; /* 0x0A2B36 */
    push_long(m, r, 0x000A2B42u); if ((rc = Pb_0A829E(m, r)) < 0) return rc; /* 0x0A2B3C */
    push_long(m, r, 0x000A2B48u); if ((rc = Pb_0AFEA6(m, r)) < 0) return rc; /* 0x0A2B42 */
    push_long(m, r, 0x000A2B4Eu); if ((rc = Pb_0B5096(m, r)) < 0) return rc; /* 0x0A2B48 */
    push_long(m, r, 0x000A2B54u); if ((rc = Pb_0B2362(m, r)) < 0) return rc; /* 0x0A2B4E */
    push_long(m, r, 0x000A2B5Au); if ((rc = sub_0A8F2C(m, r)) < 0) return rc; /* 0x0A2B54 jsr $a8f18.l (0x41F772 == 0x1A) */
    push_long(m, r, 0x000A2B60u); if ((rc = Pb_0B462E(m, r)) < 0) return rc; /* 0x0A2B5A */
    push_long(m, r, 0x000A2B66u); if ((rc = Pb_0A8474(m, r)) < 0) return rc; /* 0x0A2B60 */
    push_long(m, r, 0x000A2B6Cu); if ((rc = Pb_0AA012(m, r)) < 0) return rc; /* 0x0A2B66 */
    push_long(m, r, 0x000A2B72u); if ((rc = Pb_0AADEC(m, r)) < 0) return rc; /* 0x0A2B6C */
    push_long(m, r, 0x000A2B76u); if ((rc = Pb_0A2D66(m, r)) < 0) return rc; /* 0x0A2B72 */

    r->a[7] += 4u;                                  /* 0x0A2B76 rts */
    return 0;
}
