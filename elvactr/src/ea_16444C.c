/* ROM 0x16444C: push the object at A4 one 8-unit step further into the floor it
 * is standing in. The A4+0xAD flag picks the map side: 0xBD8A4 on the A5+0x98C
 * map when set (moving right, D0.w = 0x8000 means "off map"), 0xBD9C8 on
 * A5+0x990 otherwise (D0.w = 0x7FFF). On a hit that is still on the object's
 * side it moves A4+0x46 by +8/-8 and re-arms the A4+0x1C body with 0x1643C4. */
#include "ea_auto.h"

static inline int16_t sig(uint32_t v) { return (int16_t)(uint16_t)v; }

static inline uint16_t w16(const f3mem_t *m, uint32_t base, uint32_t off)
{
    return rd16(m, base + off);
}

/* CMP2.w: the branch's BCS means "outside" the SIGNED, inclusive bounds
 * {lo.w, hi.w} read at the operand (same rule as src/enemy/obj_119BBE.c). */
static int cmp2_inside(uint16_t v, uint16_t lo, uint16_t hi)
{
    return !((int16_t)v < (int16_t)lo || (int16_t)v > (int16_t)hi);
}


/* ---- callee 0x0BD8A4 (entry with D3 = 0) ------------------------------ */
/* Tile map A5+0x98C probe, then the object list at 0x41B81C; D0.w = hit
 * value (0x8000 when out of range) and A0 = hit record (0xBD5AE default). */
static uint16_t h_BD8A4(const f3mem_t *m, uint32_t a5, uint16_t d0, uint16_t d1,
                        uint32_t *a0_out)
{
    uint16_t d2 = d0;                                   /* 0BD8AA */
    uint16_t d3, d4;
    uint32_t a0, a1, a2;

    d4 = (uint16_t)(d1 - w16(m, a5, 0x998u));           /* 0BD8AC */
    d4 = (uint16_t)(sig(d4) >> 2);                      /* 0BD8B2 */
    if (d4 >= w16(m, a5, 0x99Cu))                       /* 0BD8B4 bcc */
        goto oob;
    d4 = (uint16_t)(d0 - w16(m, a5, 0x99Au));           /* 0BD8BA */
    d4 = (uint16_t)(sig(d4) >> 1);                      /* 0BD8C0 */
    if (d4 >= w16(m, a5, 0x99Eu))                       /* 0BD8C2 bcc */
        goto oob;

    a0 = rd32(m, a5 + 0x98Cu);                          /* 0BD8C8 */
    d4 = rd16(m, a0 + (uint32_t)(int32_t)sig(d4) * 2u); /* 0BD8F6 (a0,d4.w*2) */
    d4 = (uint16_t)-(int16_t)d4;                        /* 0BD8FA neg.w */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)(int32_t)sig(d4) * 2u - 2u); /* 0BD8FC adda.w */
    a0 -= 4u;                                           /* 0BD900 subq.w #4,a0 */
    goto scan;

oob:
    d0 = 0x8000u;                                       /* 0BD896 */
    a0 = 0xBD5AEu;                                      /* 0BD89A */
    goto objects;                                       /* 0BD8A0 bra.w $bd90c */
scan:
    a0 += 4u;                                           /* 0BD902 */
    while (sig(d1) < sig(rd16(m, a0)))                   /* 0BD904 blt */
        a0 += 4u;
    d0 = rd16(m, a0);                                    /* 0BD908 move.w (a0)+,d0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)sig(rd16(m, a0));            /* 0BD90A adda.w (a0),a0 */

objects:
    a2 = 0x41B81Cu;                                      /* 0BD90C */
    if (sig(rd16(m, 0x41B818u)) >= 0) {                  /* 0BD916/0BD91C bmi */
        d3 = rd16(m, 0x41B818u);
        for (;;) {
            a1 = rd32(m, a2);                            /* 0BD920 */
            a2 += 4u;
            if (rd32(m, a1 + 0x24u) != 0                     /* 0BD922 beq */
                && cmp2_inside(d2, w16(m, a1, 0x2Cu), w16(m, a1, 0x2Eu))
                && sig(d0) < sig(w16(m, a1, 0x26u))          /* 0BD930 bge */
                && sig(d1) >= sig(w16(m, a1, 0x26u))) {      /* 0BD936 blt */
                d0 = w16(m, a1, 0x26u);                      /* 0BD93C */
                a0 = a1 + 0x2Cu;                             /* 0BD940 */
            }
            if (cmp2_inside(d2, w16(m, a1, 0x3Cu), w16(m, a1, 0x3Eu))  /* 0BD944 */
                && sig(d0) < sig(w16(m, a1, 0x36u))                /* 0BD94C */
                && sig(d1) >= sig(w16(m, a1, 0x36u))) {            /* 0BD952 */
                d0 = w16(m, a1, 0x36u);                            /* 0BD958 */
                a0 = a1 + 0x3Cu;                                   /* 0BD95C */
            }
            if ((uint16_t)--d3 == 0xFFFFu)                         /* 0BD960 dbra */
                break;
        }
    }
    *a0_out = a0;                                        /* 0BD964 movem + rts */
    return d0;
}

/* ---- callee 0x0BD9C8 (entry with D3 = 0) ------------------------------ */
/* Same walk on the A5+0x990 map, mirrored comparisons; 0x7FFF default. */
static uint16_t h_BD9C8(const f3mem_t *m, uint32_t a5, uint16_t d0, uint16_t d1,
                        uint32_t *a0_out)
{
    uint16_t d2 = d0;                                   /* 0BD9CE */
    uint16_t d3, d4;
    uint32_t a0, a1, a2;

    d4 = (uint16_t)(d1 - w16(m, a5, 0x998u));           /* 0BD9D0 */
    d4 = (uint16_t)(sig(d4) >> 2);                      /* 0BD9D6 */
    if (d4 >= w16(m, a5, 0x99Cu))                       /* 0BD9D8 bcc */
        goto oob;
    d4 = (uint16_t)(d0 - w16(m, a5, 0x99Au));           /* 0BD9DE */
    d4 = (uint16_t)(sig(d4) >> 1);                      /* 0BD9E4 */
    if (d4 >= w16(m, a5, 0x99Eu))                       /* 0BD9E6 bcc */
        goto oob;

    a0 = rd32(m, a5 + 0x990u);                          /* 0BD9EC */
    d4 = rd16(m, a0 + (uint32_t)(int32_t)sig(d4) * 2u); /* 0BDA1A */
    d4 = (uint16_t)-(int16_t)d4;                        /* 0BDA1E neg.w */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)(int32_t)sig(d4) * 2u - 2u); /* 0BDA20 adda.w */
    a0 -= 4u;                                           /* 0BDA24 */
    goto scan;

oob:
    d0 = 0x7FFFu;                                       /* 0BD9BC */
    a0 = 0xBD5AEu;                                      /* 0BD9C0 */
    goto objects;                                       /* 0BD9C6 bra.b $bda30 */
scan:
    a0 += 4u;                                           /* 0BDA26 */
    while (sig(d1) > sig(rd16(m, a0)))                   /* 0BDA28 bgt */
        a0 += 4u;
    d0 = rd16(m, a0);                                    /* 0BDA2C move.w (a0)+,d0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)sig(rd16(m, a0));            /* 0BDA2E adda.w (a0),a0 */

objects:
    a2 = 0x41B81Cu;                                      /* 0BDA30 */
    if (sig(rd16(m, 0x41B818u)) >= 0) {                  /* 0BDA3A/0BDA40 bmi */
        d3 = rd16(m, 0x41B818u);
        for (;;) {
            a1 = rd32(m, a2);                            /* 0BDA44 */
            a2 += 4u;
            if (rd32(m, a1 + 0x24u) != 0                     /* 0BDA46 beq */
                && cmp2_inside(d2, w16(m, a1, 0x2Cu), w16(m, a1, 0x2Eu))
                && sig(d0) > sig(w16(m, a1, 0x24u))          /* 0BDA54 ble */
                && sig(d1) <= sig(w16(m, a1, 0x24u))) {      /* 0BDA5A bgt */
                d0 = w16(m, a1, 0x24u);                      /* 0BDA60 */
                a0 = a1 + 0x2Cu;                             /* 0BDA64 */
            }
            if (cmp2_inside(d2, w16(m, a1, 0x3Cu), w16(m, a1, 0x3Eu))  /* 0BDA68 */
                && sig(d0) > sig(w16(m, a1, 0x34u))                /* 0BDA70 */
                && sig(d1) <= sig(w16(m, a1, 0x34u))) {            /* 0BDA76 */
                d0 = w16(m, a1, 0x34u);                            /* 0BDA7C */
                a0 = a1 + 0x3Cu;                                   /* 0BDA80 */
            }
            if ((uint16_t)--d3 == 0xFFFFu)                         /* 0BDA84 dbra */
                break;
        }
    }
    *a0_out = a0;                                        /* 0BDA88 movem + rts */
    return d0;
}

/* cmp2: C set when the value is outside [lo,hi] (range reversed when
 * lo > hi); Z set when it equals either bound. */
int Ea_16444C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], a0 = r->a[0], t;

    if ((rd8(m, a4 + 0x00ADu) & 1u) != 0u) {           /* 0x16444C btst.b #0 */
        d0 = set_word(d0, (uint16_t)(rd16(m, a4 + 0x0046u) + 0x0010u)); /* 0x164456 */
        d1 = set_word(d1, (uint16_t)(rd16(m, a4 + 0x004Au) - 0x0008u)); /* 0x16445E */
        t = d0; d0 = d1; d1 = t;                       /* 0x164466 exg.l d1,d0 */
        d0 = set_word(d0, h_BD8A4(m, a5, (uint16_t)d0, (uint16_t)d1, &a0)); /* 0x164468 */
        if ((uint16_t)d0 == 0x8000u)                   /* 0x164472 beq.w */
            goto out;
        if ((int16_t)(uint16_t)d0 < (int16_t)rd16(m, a4 + 0x0046u)) /* 0x16447A blt.w */
            goto out;
        wr16(m, a4 + 0x0046u, (uint16_t)(rd16(m, a4 + 0x0046u) + 0x0008u)); /* 0x16447E */
    } else {
        d0 = set_word(d0, (uint16_t)(rd16(m, a4 + 0x0046u) - 0x0010u)); /* 0x164488 */
        d1 = set_word(d1, (uint16_t)(rd16(m, a4 + 0x004Au) - 0x0008u)); /* 0x164490 */
        t = d0; d0 = d1; d1 = t;                       /* 0x164498 exg.l d1,d0 */
        d0 = set_word(d0, h_BD9C8(m, a5, (uint16_t)d0, (uint16_t)d1, &a0)); /* 0x16449A */
        if ((uint16_t)d0 == 0x7FFFu)                   /* 0x1644A4 beq.w */
            goto out;
        if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, a4 + 0x0046u)) /* 0x1644AC bgt.w */
            goto out;
        wr16(m, a4 + 0x0046u, (uint16_t)(rd16(m, a4 + 0x0046u) - 0x0008u)); /* 0x1644B0 */
    }

    wr32(m, a4 + 0x001Cu, 0x001643C4u);                /* 0x1644B6 */
    a0 = a4 + 0x0034u;                                 /* 0x1644BE lea $34(a4),a0 */
    wr32(m, a4 + 0x0020u, a0);                         /* 0x1644C2 */
    wr16(m, a4 + 0x0044u, 0u);                         /* 0x1644C6 clr.w $44(a4) */

out:
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] = sp + 4u;
    return 0;
}
