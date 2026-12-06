/* ROM 0x0CB5DA: boss phase-0/phase-1 state machine (approach, orbital movement, minion spawn, HP bar). */
/* Stack fix: call Bb_0CC208/Bb_0CD5FC and push all missing bsr/jsr/movem frames in 0CB5DA/0CB698/0CB972/0D1788. */
#include "bb_auto.h"

/* ROM 0x0174B2: find the first free record with bit 7 of byte 0 clear. */
static void h_0174B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 0x0Cu);         /* 0x0174B6 */
    uint16_t d0 = rd16(m, sp + 8u), d1 = rd16(m, sp + 0x0Au); /* 0x0174BA-0x0174BE */
    uint32_t d2 = 0u;                          /* 0x0174C2 */

    wr32(m, sp - 16u, r->d[0]);                /* 0x0174B2 movem.l d0-d2/a0,-(a7) */
    wr32(m, sp - 12u, r->d[1]);
    wr32(m, sp - 8u, r->d[2]);
    wr32(m, sp - 4u, r->a[0]);
    for (;;) {
        if (!(rd8(m, a0) & 0x80u)) {           /* 0x0174C4 */
            wr8(m, a0, 0u);                    /* 0x0174CA-0x0174E0 */
            wr8(m, a0 + 1u, 0u);
            wr8(m, a0 + 2u, 0u);
            wr8(m, a0 + 3u, 0u);
            wr8(m, a0 + 0x0Fu, 0u);
            wr32(m, sp + 4u, a0);              /* 0x0174E6 */
            wr16(m, sp + 8u, (uint16_t)d2);    /* 0x0174EA */
            break;
        }
        a0 += (uint32_t)(int32_t)(int16_t)d1;  /* 0x0174F0 */
        d2 += 1u;                              /* 0x0174F2 */
        d0 = (uint16_t)(d0 - 1u);              /* 0x0174F4 */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                             /* 0x0174F8-0x0174FC */
}

/* ROM 0x01BC70: return cached palette slot for group SP+4, or 0 if cache is full. */
static int h_01BC70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint16_t group = rd16(m, sp + 4u);
    uint8_t slot = rd8(m, a5 + 0x32Bu + (uint32_t)(int32_t)(int16_t)group); /* 0x01BC78 */

    wr32(m, sp - 16u, r->d[0]);                /* 0x01BC70 movem.l d0-d2/a0,-(a7) */
    wr32(m, sp - 12u, r->d[1]);
    wr32(m, sp - 8u, r->d[2]);
    wr32(m, sp - 4u, r->a[0]);
    if (slot == 0u) {                          /* 0x01BC7E */
        if (((uint8_t)(rd8(m, a5 + 0x32Au) - 8u) & 0x80u) != 0u) /* 0x01BC80-0x01BC8A */
            return -1;                         /* 0x01BCC0 Line-A 0xA01F */
        wr16(m, sp + 4u, 0u);                  /* 0x01BCD0 */
    } else {
        wr16(m, sp + 4u, slot);                /* 0x01BCCA */
    }
    r->a[7] += 4u;                             /* 0x01BCD6-0x01BCDA */
    return 0;
}

/* ROM 0x0C95AA: advance the two enemy parameter sequences into +0x7A and +0x78. */
static void h_0C95AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5], a6 = r->a[6];
    uint8_t i1 = rd8(m, a5 + 0x6EC8u), i2 = rd8(m, a5 + 0x6EC9u);
    uint16_t v;

    wr32(m, sp - 12u, r->d[0]);                /* 0x0C95AA movem.l d0-d2,-(a7) */
    wr32(m, sp - 8u, r->d[1]);
    wr32(m, sp - 4u, r->d[2]);
    if ((int8_t)i1 > 0x14) i1 = 0u;            /* 0x0C95B2-0x0C95BA */
    if ((int8_t)i2 > 0x14) i2 = 0u;            /* 0x0C95BE-0x0C95C6 */
    v = rd16(m, 0x000C94F4u + 2u * i1);        /* 0x0C95CA-0x0C95CE */
    if (v & 0x80u) { v = rd16(m, 0x000C94F4u); i1 = 0u; } /* 0x0C95D4-0x0C95DC */
    wr16(m, a6 + 0x7Au, v);                    /* 0x0C95E0 */
    v = rd16(m, 0x000C951Eu + 2u * i2);        /* 0x0C95E4-0x0C95E8 */
    if (v & 0x80u) { v = rd16(m, 0x000C951Eu); i2 = 0u; } /* 0x0C95EE-0x0C95F6 */
    wr16(m, a6 + 0x78u, v);                    /* 0x0C95FA */
    wr8(m, a5 + 0x6EC8u, (uint8_t)(i1 + 1u));  /* 0x0C95FE */
    wr8(m, a5 + 0x6EC9u, (uint8_t)(i2 + 1u));  /* 0x0C9602 */
    r->a[7] += 4u;                             /* 0x0C9606-0x0C960A */
}

/* ROM 0x0BE618: initialize spawned minion slot A6 with palette group 1 and mode 4. */
static int h_0BE618(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], saved_d0 = r->d[0];
    uint16_t slot, seed;

    push_long(m, r, saved_d0);                 /* 0x0BE618 movem.l d0,-(a7) */
    push_long(m, r, 0x000BE6B0u);              /* 0x0BE61C */
    push_word(m, r, 1u);                       /* 0x0BE620 */
    push_long(m, r, 0x000BE62Au);              /* 0x0BE624 jsr $1bc70 */
    if (h_01BC70(m, r) < 0)
        return -1;
    slot = rd16(m, r->a[7]);                   /* 0x0BE62A */
    r->d[0] = set_word(r->d[0], slot);
    r->a[7] += 6u;                             /* 0x0BE62C */
    if (slot == 0u) {                          /* 0x0BE630-0x0BE638 */
        wr32(m, a6, 0u);
    } else {
        wr8(m, a6 + 0x0Eu, (uint8_t)slot);     /* 0x0BE63A */
        wr8(m, a6 + 0x5Eu, (uint8_t)slot);     /* 0x0BE63E */
        wr16(m, a6 + 4u, 0x14u);               /* 0x0BE642 */
        wr16(m, a6 + 0x10u, 0u);               /* 0x0BE648 */
        wr8(m, a6 + 0x0Eu, 0u);                /* 0x0BE654 */
        wr16(m, a6 + 0x18u, 0x8687u);          /* 0x0BE65A */
        seed = rd16(m, a5 + 0x6E7Au);          /* 0x0BE660 */
        r->d[0] = set_word(r->d[0], (uint16_t)(seed & 0x3Fu)); /* 0x0BE664 */
        wr16(m, a6 + 0x12u, (uint16_t)(0x100u + (seed & 0x3Fu))); /* 0x0BE64E, 0x0BE664-0x0BE668 */
        wr16(m, a5 + 0x6E7Au, (uint16_t)(seed + 2u)); /* 0x0BE66C */
        push_long(m, r, a6);                   /* 0x0BE670 */
        push_word(m, r, 4u);                   /* 0x0BE672 */
        push_long(m, r, 0x000BE67Cu);          /* 0x0BE676 jsr $1be54 */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                         /* 0x0BE67C */
        push_long(m, r, 0x000BE686u);          /* 0x0BE680 jsr $c95aa */
        h_0C95AA(m, r);
        wr16(m, a6 + 0x76u, 0u);               /* 0x0BE686 */
        wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 4u)); /* 0x0BE68A */
        wr8(m, a6 + 0x60u, (rd8(m, a6) & 2u) ? 1u : 2u); /* 0x0BE690-0x0BE69C */
        wr8(m, a6 + 0x61u, 0u);                /* 0x0BE6A2 */
        wr16(m, a6 + 0x62u, 0u);               /* 0x0BE6A6 */
    }
    r->d[0] = saved_d0;                        /* 0x0BE6AA */
    r->a[7] += 8u;                             /* 0x0BE6AE rts */
    return 0;
}

/* ROM 0x0CBCBA: initialize spawned minion slot A0 from boss A6 using descriptor 0x0BE57C. */
static int h_0CBCBA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a6 = r->a[6], sp = r->a[7];
    uint32_t sv[8];
    uint32_t desc, init_fn;

    sv[0] = r->d[0]; sv[1] = r->d[1]; sv[2] = r->d[2]; sv[3] = r->d[3];
    sv[4] = a0;      sv[5] = r->a[1]; sv[6] = r->a[2]; sv[7] = r->a[3];
    r->a[7] -= 32u;                            /* 0x0CBCBA movem.l d0-d3/a0-a3,-(a7) */
    for (int i = 0; i < 8; ++i)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv[i]);

    wr32(m, a0, 0u);                           /* 0x0CBCBE */
    wr8(m, a0, 0x8Cu);                         /* 0x0CBCC4 */
    wr16(m, a0 + 4u, 0x14u);                   /* 0x0CBCC8 */
    wr16(m, a0 + 0x10u, 0u);                   /* 0x0CBCCE */
    wr8(m, a0 + 0x0Eu, 0u);                    /* 0x0CBCD4 */
    wr16(m, a0 + 0x12u, 0x100u);               /* 0x0CBCDA */
    wr32(m, a0 + 6u, rd32(m, a6 + 6u));        /* 0x0CBCE0 */
    wr32(m, a0 + 0x1Au, rd32(m, a6 + 6u));     /* 0x0CBCE6 */
    wr32(m, a0 + 0x0Au, rd32(m, a6 + 0x0Au));  /* 0x0CBCEC */
    wr32(m, a0 + 0x1Eu, rd32(m, a6 + 0x0Au));  /* 0x0CBCF2 */
    wr16(m, a0 + 0x5Au, rd16(m, a6 + 0x0Au));  /* 0x0CBCF8 */
    wr16(m, a0 + 0x4Eu, 1u);                   /* 0x0CBCFE */
    wr32(m, a0 + 0x22u, 0x000BE594u);          /* 0x0CBD04 */

    desc = 0x000BE57Cu;                        /* 0x0CBD0C */
    init_fn = rd32(m, desc);                   /* 0x0CBD12 */
    desc += 4u;
    r->a[2] = desc;
    r->a[3] = init_fn;
    wr32(m, a0 + 0x32u, desc);                 /* 0x0CBD14 */
    push_long(m, r, a6);                       /* 0x0CBD18 movem.l a0/a6,-(a7) */
    push_long(m, r, a0);
    r->a[6] = a0;                              /* 0x0CBD1C */
    push_long(m, r, 0x000CBD20u);              /* 0x0CBD1E jsr (a3) */
    if (init_fn != 0x000BE618u)
        return -1;
    if (h_0BE618(m, r) < 0)
        return -1;
    r->a[0] = rd32(m, r->a[7]);                /* 0x0CBD20 movem.l (a7)+,a0/a6 */
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    wr16(m, a0 + 0x54u, rd16(m, a0 + 0x3Eu));  /* 0x0CBD24 */
    wr16(m, a0 + 0x58u, 0u);                   /* 0x0CBD2A */
    wr16(m, a0 + 0x76u, 0xAAu);                /* 0x0CBD30 */
    wr32(m, a0 + 0x40u, 0u);                   /* 0x0CBD36 */

    r->d[0] = sv[0]; r->d[1] = sv[1]; r->d[2] = sv[2]; r->d[3] = sv[3];
    r->a[0] = sv[4]; r->a[1] = sv[5]; r->a[2] = sv[6]; r->a[3] = sv[7];
    r->a[7] = sp + 4u;                         /* 0x0CBD3E-0x0CBD42 */
    return 0;
}

/* ROM 0x0CB700 / 0x0CB7C4 / 0x0CB888: steer boss A6 toward (tx, ty) and clamp velocity. */
static int steer_towards(const f3mem_t *m, f3regs_t *r, uint16_t reload,
                         uint32_t tx, uint32_t ty, int16_t max_pos,
                         int16_t max_neg, int16_t clamp_x_hi,
                         uint32_t ret1, uint32_t ret2)
{
    uint32_t a6 = r->a[6];
    uint16_t t = (uint16_t)(rd16(m, a6 + 0x70u) - 1u);
    uint16_t ang;
    uint32_t vx, vy;
    int16_t wx, wy;

    wr16(m, a6 + 0x70u, t);                    /* subq.w #1,$70(a6) */
    if ((int16_t)t < 0) {                      /* bpl */
        wr16(m, a6 + 0x70u, reload);
        wr8(m, a6 + 0x74u, (uint8_t)(rd8(m, a6 + 0x74u) + 1u));
    }
    r->d[0] = 0u;                              /* moveq #0,d0 */
    push_long(m, r, tx);
    push_long(m, r, ty);
    push_long(m, r, rd32(m, a6 + 6u));
    push_long(m, r, rd32(m, a6 + 0x0Au));
    push_word(m, r, 0u);
    push_long(m, r, 0u);
    push_long(m, r, ret1);                     /* jsr $bdc16 */
    if (Bb_0BDC16(m, r) < 0)
        return -1;
    ang = (uint16_t)(rd16(m, r->a[7] + 4u) >> 8);
    r->a[7] += 0x16u;
    push_word(m, r, ang);
    push_word(m, r, 0x20u);
    push_long(m, r, 0u);
    push_long(m, r, 0u);
    push_long(m, r, ret2);                     /* jsr $bdd3e */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    vx = rd32(m, r->a[7] + 4u);
    vy = rd32(m, r->a[7]);
    r->a[7] += 0x0Cu;
    vx += rd32(m, a6 + 0x68u);
    vy += rd32(m, a6 + 0x6Cu);
    wr32(m, a6 + 0x68u, vx);
    wr32(m, a6 + 0x6Cu, vy);
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + vx);
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + vy);
    r->d[0] = vx;
    r->d[1] = vy;

    wx = (int16_t)rd16(m, a6 + 0x68u);
    if (wx < 0) {
        if (wx <= max_neg)
            wr16(m, a6 + 0x68u, (uint16_t)max_neg);
    } else if (wx >= max_pos) {
        wr16(m, a6 + 0x68u, (uint16_t)clamp_x_hi);
    }
    wy = (int16_t)rd16(m, a6 + 0x6Cu);
    if (wy < 0) {
        if (wy <= max_neg)
            wr16(m, a6 + 0x6Cu, (uint16_t)max_neg);
    } else if (wy >= max_pos) {
        wr16(m, a6 + 0x6Cu, (uint16_t)max_pos);
    }
    r->a[7] += 4u;                             /* rts */
    return 0;
}

/* ROM 0x0CB698: boss phase 0 (intro flight to center). */
static int h_0CB698(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t sub = rd8(m, a6 + 0x74u);

    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u)); /* 0x0CB698 */
    wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 0x40u)); /* 0x0CB69E */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u)); /* 0x0CB6A4 */
    r->d[0] = (uint32_t)sub;                   /* 0x0CB6AA-0x0CB6AC */
    push_long(m, r, 0x000CB6B6u);              /* 0x0CB6B0 */
    switch (sub) {
    case 0u:                                   /* 0x0CB6E6 */
        wr16(m, a6 + 0x10u, 0xFFFFu);
        wr16(m, a6 + 0x70u, 0x3Cu);
        wr32(m, a6 + 0x68u, 0u);
        wr32(m, a6 + 0x6Cu, 0u);
        wr8(m, a6 + 0x74u, 1u);
        r->a[7] += 4u;
        break;
    case 1u:                                   /* 0x0CB700 */
        if (steer_towards(m, r, 0x1Eu, 0x00500000u, 0x00D00000u, 8, -8, 8,
                          0x000CB736u, 0x000CB758u) < 0)
            return -1;
        break;
    case 2u:                                   /* 0x0CB7C4 */
        if (steer_towards(m, r, 0x5Au, 0x01300000u, 0x00D00000u, 8, -8, 8,
                          0x000CB7FAu, 0x000CB81Cu) < 0)
            return -1;
        break;
    case 3u:                                   /* 0x0CB888 */
        if (steer_towards(m, r, 0x1Eu, 0x00A00000u, 0x00700000u, 8, -3, 3,
                          0x000CB8BEu, 0x000CB8E0u) < 0)
            return -1;
        break;
    case 4u: {                                 /* 0x0CB94C */
        uint16_t t = (uint16_t)(rd16(m, a6 + 0x70u) - 1u);
        wr16(m, a6 + 0x70u, t);
        if ((int16_t)t < 0) {
            wr32(m, a6 + 6u, 0x00A00000u);
            wr32(m, a6 + 0x0Au, 0x00700000u);
            wr16(m, a6 + 0x64u, rd16(m, a5 + 0x6EDEu));
            wr8(m, a6 + 0x74u, 0u);
            wr8(m, a6 + 0x67u, (uint8_t)(rd8(m, a6 + 0x67u) + 1u));
        }
        r->a[7] += 4u;
        break;
    }
    default:
        return -1;
    }
    /* 0x0CB6B8, 0x0CB6BC: bsr.w 0x0CB6D6 twice */
    push_long(m, r, 0x000CB6BCu);
    if (rd16(m, a6 + 0x10u) != 0u) {
        wr8(m, a6 + 0x10u, (uint8_t)(rd8(m, a6 + 0x10u) - 1u));
        wr8(m, a6 + 0x11u, (uint8_t)(rd8(m, a6 + 0x11u) - 1u));
    }
    r->a[7] += 4u;
    push_long(m, r, 0x000CB6C0u);
    if (rd16(m, a6 + 0x10u) != 0u) {
        wr8(m, a6 + 0x10u, (uint8_t)(rd8(m, a6 + 0x10u) - 1u));
        wr8(m, a6 + 0x11u, (uint8_t)(rd8(m, a6 + 0x11u) - 1u));
    }
    r->a[7] += 4u;
    r->a[7] += 4u;                             /* 0x0CB6C0 rts */
    return 0;
}

/* ROM 0x0CBBC4: spawn up to 2 minions when timer +0x64 underflows and enemy count <= A5+0x6EDE. */
static int h_0CBBC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t t = (uint16_t)(rd16(m, a6 + 0x64u) - 1u);

    wr16(m, a6 + 0x64u, t);                    /* 0x0CBBC4 */
    if ((int16_t)t >= 0)                       /* 0x0CBBC8 bpl */
        goto out;
    wr16(m, a6 + 0x64u, rd16(m, a6 + 0x68u));  /* 0x0CBBCC */
    if ((int16_t)rd16(m, a6 + 0x0Au) > 0x70)   /* 0x0CBBD2-0x0CBBD8 bgt */
        goto out;

    {
        uint16_t cnt = 0u;
        uint32_t scan = 0x00404148u + 0x80u;   /* 0x0CBBDE-0x0CBBE4 */
        for (int i = 0x0F; i >= 0; --i) {      /* 0x0CBBE8-0x0CBBF8 */
            if (rd8(m, scan) & 0x80u)
                cnt++;
            scan += 0x80u;
        }
        r->d[1] = cnt;
        r->a[0] = scan;
        r->d[0] = 0x0000FFFFu;
        if ((int16_t)cnt > (int16_t)rd16(m, a5 + 0x6EDEu)) /* 0x0CBBFC-0x0CBC00 bgt */
            goto out;
    }

    {
        uint32_t tbl = 0x000CBC9Au + (uint32_t)rd8(m, a6 + 0x62u) * 4u; /* 0x0CBC04-0x0CBC0A */
        r->a[1] = tbl;
        for (int16_t i = 1; i >= 0; --i) {     /* 0x0CBC12-0x0CBC60 */
            uint32_t slot;
            uint8_t dir;

            r->d[0] = (uint32_t)(uint16_t)i;   /* 0x0CBC12 moveq #1,d0 / dbra */

            push_long(m, r, 0x00404148u);      /* 0x0CBC14 */
            push_word(m, r, 0x80u);            /* 0x0CBC1A */
            push_word(m, r, 0x10u);            /* 0x0CBC1E */
            push_long(m, r, 0u);               /* 0x0CBC22 */
            push_long(m, r, 0x000CBC2Eu);      /* 0x0CBC28 jsr $174b2 */
            h_0174B2(m, r);
            slot = rd32(m, r->a[7]);           /* 0x0CBC2E */
            r->a[7] += 0x0Cu;                  /* 0x0CBC30 */
            r->a[0] = slot;
            if (slot == 0u) {                  /* 0x0CBC34-0x0CBC3A */
                r->d[0] = (uint32_t)(uint16_t)i;
                goto out;
            }
            push_long(m, r, 0x000CBC40u);      /* 0x0CBC3C bsr.w $cbcba */
            if (h_0CBCBA(m, r) < 0)
                return -1;
            dir = rd8(m, tbl + (uint32_t)i);   /* 0x0CBC40 */
            wr8(m, slot + 0x60u, dir);
            r->d[1] = (uint32_t)dir;           /* 0x0CBC46-0x0CBC48 */
            {
                uint32_t anim = rd32(m, 0x000CBCAAu + (uint32_t)dir * 4u); /* 0x0CBC4C */
                wr32(m, slot + 0x26u, anim);
                wr32(m, slot + 0x2Au, anim);   /* 0x0CBC56 */
                wr16(m, slot + 0x2Eu, 0u);     /* 0x0CBC5C */
            }
        }
        r->d[0] = 0x0000FFFFu;
        if (rd8(m, a5 - 0x7E62u) == 0u && rd8(m, a5 + 0x21Cu) != 0u &&
            rd8(m, a5 - 0x326Bu) != 2u) {      /* 0x0CBC64-0x0CBC76 */
            goto out;                          /* 0x0CBC78-0x0CBC84: 0x5F != 0x8B -> skip */
        }
        wr16(m, a5 - 0x32B4u, 0x5Fu);          /* 0x0CBC86 */
        push_word(m, r, 0x5Fu);                /* 0x0CBC8C */
        push_long(m, r, 0x000CBC96u);          /* 0x0CBC90 jsr $f42e6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                         /* 0x0CBC96 */
    }
out:
    r->a[7] += 4u;                             /* 0x0CBC98 rts */
    return 0;
}

/* ROM 0x0CB972: boss phase 1 (bounce around edges, spawn minions, handle hits and defeat). */
static int h_0CB972(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t d0;
    uint32_t d5;
    uint8_t dir;

    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) & ~0x80u)); /* 0x0CB972 */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x40u)); /* 0x0CB978 */

    push_long(m, r, 0x000CB982u);              /* 0x0CB97E bsr.w $cc1b6 */
    d0 = rd16(m, a5 + 0x6D3Cu);                /* 0x0CC1B6 */
    wr16(m, a6 + 0x68u, rd16(m, 0x000CC1C8u + (uint32_t)(int32_t)(int16_t)d0 * 2u));
    r->d[0] = d0;
    r->a[7] += 4u;                             /* 0x0CC1C6 rts */

    push_long(m, r, 0x000CB986u);              /* 0x0CB982 bsr.w $cb9b2 */
    d0 = rd16(m, a5 + 0x1C8u);                 /* 0x0CB9B2 */
    d5 = rd32(m, 0x0001BCE0u + (uint32_t)(int32_t)(int16_t)d0 * 4u);
    r->d[5] = d5;
    r->a[7] += 4u;                             /* 0x0CB9BE rts */

    dir = rd8(m, a6 + 0x62u);                  /* 0x0CB986-0x0CB988 */
    push_long(m, r, 0x000CB992u);              /* 0x0CB98C jsr ([$cb9a2,pc,d0.w*4]) */
    switch (dir) {                             /* 0x0CB98C */
    case 0u:                                   /* 0x0CBA64 */
        if (rd8(m, a6 + 1u) & 4u) {
            if (rd8(m, a6 + 2u) & 1u) {
                wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d5);
                wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d5);
                wr8(m, a6 + 0x62u, 2u);
            } else {
                wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d5);
                wr8(m, a6 + 0x62u, 1u);
            }
        } else if (rd8(m, a6 + 2u) & 1u) {
            wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d5);
            wr8(m, a6 + 0x62u, 3u);
        }
        break;
    case 1u:                                   /* 0x0CBAA4 */
        if (rd8(m, a6 + 1u) & 8u) {
            if (rd8(m, a6 + 2u) & 1u) {
                wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d5);
                wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d5);
                wr8(m, a6 + 0x62u, 3u);
            } else {
                wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d5);
                wr8(m, a6 + 0x62u, 0u);
            }
        } else if (rd8(m, a6 + 2u) & 1u) {
            wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d5);
            wr8(m, a6 + 0x62u, 2u);
        }
        break;
    case 2u:                                   /* 0x0CBAE4 */
        if (rd8(m, a6 + 1u) & 8u) {
            if (rd8(m, a6 + 2u) & 2u) {
                wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d5);
                wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - d5);
                wr8(m, a6 + 0x62u, 0u);
            } else {
                wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d5);
                wr8(m, a6 + 0x62u, 3u);
            }
        } else if (rd8(m, a6 + 2u) & 2u) {
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d5);
            wr8(m, a6 + 0x62u, 1u);
        }
        break;
    case 3u:                                   /* 0x0CBB24 */
        if (rd8(m, a6 + 1u) & 4u) {
            if (rd8(m, a6 + 2u) & 2u) {
                wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d5);
                wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - d5);
                wr8(m, a6 + 0x62u, 1u);
            } else {
                wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d5);
                wr8(m, a6 + 0x62u, 2u);
            }
        } else if (rd8(m, a6 + 2u) & 2u) {
            wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - d5);
            wr8(m, a6 + 0x62u, 0u);
        }
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                             /* rts from direction handler */

    push_long(m, r, 0x000CB998u);              /* 0x0CB994 bsr.w $cbb64 */
    dir = rd8(m, a6 + 0x62u);                  /* 0x0CBB64 */
    switch (dir) {
    case 0u:
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d5);
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - d5);
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~1u));
        break;
    case 1u:
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d5);
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - d5);
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 1u));
        break;
    case 2u:
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d5);
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d5);
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 1u));
        break;
    case 3u:
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d5);
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d5);
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~1u));
        break;
    default:
        return -1;
    }
    r->d[0] = (uint32_t)dir;
    r->a[7] += 4u;                             /* 0x0CBB64 rts */

    push_long(m, r, 0x000CB99Cu);              /* 0x0CB998 bsr.w $cbbc4 */
    if (h_0CBBC4(m, r) < 0)
        return -1;

    push_long(m, r, 0x000CB9A0u);              /* 0x0CB99C bsr.w $cb9c0 */
    {
        uint16_t thresh = rd16(m, a5 + 0x6EF0u);
        uint16_t hp = rd16(m, a6 + 0x60u);

        if ((int16_t)thresh > (int16_t)hp && rd32(m, a6 + 0x26u) != 0x000CB254u) {
            wr32(m, a6 + 0x26u, 0x000CB254u);
            wr32(m, a6 + 0x2Au, 0x000CB254u);
            wr16(m, a6 + 0x2Eu, 0u);
        }
        thresh = rd16(m, a5 + 0x6EF0u);        /* 0x0CB9E8 */
        r->d[0] = set_word(r->d[0], thresh);
        wr8(m, a6 + 0x0Eu, ((int16_t)thresh > (int16_t)hp) ? 0xAEu : 0xAAu); /* 0x0CB9F2-0x0CB9FA */
        if (rd8(m, a6 + 0x72u) != 0u) {        /* 0x0CBA00 */
            wr8(m, a6 + 0x72u, (uint8_t)(rd8(m, a6 + 0x72u) - 1u));
            wr8(m, a6, (uint8_t)(rd8(m, a6) ^ 4u));
        } else {
            wr8(m, a6, (uint8_t)(rd8(m, a6) | 4u));
        }
        if (rd8(m, a6 + 3u) & 0x10u) {         /* 0x0CBA14 */
            hp = (uint16_t)(hp - 1u);
            wr16(m, a6 + 0x60u, hp);
            wr16(m, a5 + 0x6F0Cu, (uint16_t)(rd16(m, a5 + 0x6F0Cu) - 1u));
            wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~0x10u));
            if (rd8(m, a6 + 0x72u) == 0u)
                wr8(m, a6 + 0x0Eu, 0x78u);
            wr8(m, a6 + 0x72u, 4u);
        }
        if ((int16_t)hp <= 0) {                /* 0x0CBA3C-0x0CBA42 */
            uint32_t enemy = a5 - 0x3EB8u;     /* 0x0CBF50 */

            push_long(m, r, 0x000CBA48u);      /* 0x0CBA44 bsr.w $cbf50 */
            push_long(m, r, r->a[0]);          /* 0x0CBF50 movem.l d0/a0,-(a7) */
            push_long(m, r, r->d[0]);
            for (int i = 0x0F; i >= 0; --i) {
                if ((rd8(m, enemy) & 0x80u) && !(rd8(m, enemy + 3u) & 0x80u)) {
                    wr16(m, enemy + 0x58u, 2u);
                    wr16(m, enemy + 0x76u, 0xAAu);
                    push_long(m, r, enemy);
                    push_word(m, r, 0u);
                    push_long(m, r, 0x000CBF82u);
                    if (Bb_01BE54(m, r) < 0)
                        return -1;
                    r->a[7] += 6u;
                }
                enemy += 0x80u;
            }
            r->d[0] = rd32(m, r->a[7]);        /* 0x0CBF8E movem.l (a7)+,d0/a0 */
            r->a[0] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            r->a[7] += 4u;                     /* 0x0CBF92 rts */
            wr32(m, r->a[4], 0x000CB612u);     /* 0x0CBA48 */
            wr32(m, a6 + 0x2Au, 0x000CB214u);  /* 0x0CBA4E */
            wr16(m, a6 + 0x2Eu, 0u);           /* 0x0CBA56 */
            wr8(m, a6 + 0x67u, 0u);            /* 0x0CBA5A */
            wr8(m, a6 + 0x0Eu, 0u);            /* 0x0CBA5E */
        }
        r->a[7] += 4u;                         /* 0x0CBA62 rts */
    }
    r->a[7] += 4u;                             /* 0x0CB9A0 rts */
    return 0;
}

/* ROM 0x0D1788: update the boss HP bar tilemap display. */
static int h_0D1788(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv[11];
    uint8_t state;
    uint16_t d0;

    for (int i = 0; i < 6; ++i) sv[i] = r->d[i];
    for (int i = 0; i < 5; ++i) sv[6 + i] = r->a[i];
    r->a[7] -= 44u;                            /* 0x0D1788 movem.l d0-d5/a0-a4,-(a7) */
    for (int i = 0; i < 11; ++i)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv[i]);

    push_long(m, r, 0x000D1790u);              /* 0x0D178C bsr.w $d17b0 */
    d0 = rd8(m, a5 + 0x6F1Au);                 /* 0x0D17B0-0x0D17B2 */
    r->d[4] = set_word(r->d[4], d0);           /* 0x0D17B6 */
    r->d[5] = set_word(r->d[5], rd16(m, 0x000D17C2u + (uint32_t)d0 * 2u)); /* 0x0D17B8 */
    r->a[7] += 4u;                             /* 0x0D17C0 rts */

    state = rd8(m, a5 + 0x6F0Eu);              /* 0x0D1792 */
    r->d[0] = (uint32_t)state;
    push_long(m, r, 0x000D179Cu);              /* 0x0D1796 jsr ([$d17a4,pc,d0.w*4]) */
    if (state == 2u) {                         /* 0x0D18D6 */
        wr8(m, a5 + 0x6F14u, 0u);
    } else {
        return -1; /* 0x0D17D4 / 0x0D1866 (no capture reaches it yet, not counted) */
    }
    r->a[7] += 4u;                             /* 0x0D18DA rts */

    for (int i = 0; i < 6; ++i) r->d[i] = sv[i]; /* 0x0D179E */
    for (int i = 0; i < 5; ++i) r->a[i] = sv[6 + i];
    r->a[7] = sp + 4u;                         /* 0x0D17A2 rts */
    return 0;
}

int Bb_0CB5DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t phase;

    wr32(m, r->a[4], 0x000CB5DAu);             /* 0x0CB5DA */
    wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 0x80u)); /* 0x0CB5E0 */
    wr16(m, a6 + 0x16u, 6u);                   /* 0x0CB5E6 */
    push_long(m, r, 0x000CB5F0u);              /* 0x0CB5EC bsr.w $cc208 */
    if (Bb_0CC208(m, r) < 0)
        return -1;
    phase = rd8(m, a6 + 0x67u);                /* 0x0CB5F0-0x0CB5F2 */
    r->d[0] = (uint32_t)phase;
    push_long(m, r, 0x000CB5FCu);              /* 0x0CB5F6 jsr ([$cb60a,pc,d0.w*4]) */
    switch (phase) {
    case 0u:
        if (h_0CB698(m, r) < 0)
            return -1;
        break;
    case 1u:
        if (h_0CB972(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    push_long(m, r, 0x000CB602u);              /* 0x0CB5FE bsr.w $cd5fc */
    if (Bb_0CD5FC(m, r) < 0)
        return -1;
    push_long(m, r, 0x000CB608u);              /* 0x0CB602 jsr $d1788 */
    if (h_0D1788(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0CB608 rts */
    return 0;
}
