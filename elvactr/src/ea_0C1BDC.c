/* ROM 0x0C1BDC: check the pickup records listed at 0x41D924 (count at
 * 0x41D920) against the object at A4 while A4+0x30 is non-negative; on an
 * exact X/Y match (after A4+0xA4+0xDC / A4+0xA0+0xE2) it clears the record's
 * low bits, drops the A5+0x1C22/0x1C14 sprite priority words, re-bases the
 * camera scroll through 0x0C1D48, and arms the A4+0x3E record plus the
 * 0x0C76EA sprite slot. */
#include "ea_auto.h"

/* 0x0C2904: d0.w = 0xFFFF when A4+0x30 is non-negative (tst.w ; spl.b ; ext.w). */
static uint32_t ea_flag_clear_word(const f3mem_t *m, uint32_t d0, uint32_t a4)
{
    uint8_t b = (int16_t)rd16(m, a4 + 0x30u) >= 0 ? 0xFFu : 0x00u;

    return set_word(d0, (uint16_t)(int16_t)(int8_t)b);
}

/* 0x0C1D48: split the absolute script position in d0 into the A5+0x1BB0
 * (within-block) and A5+0x1BDC (block base) words, 0x20000 at A5+0x1BE0. */
static void ea_rebase_scroll(const f3mem_t *m, f3regs_t *r, uint32_t a5)
{
    uint32_t d0 = r->d[0] - rd32(m, a5 + 0x1BACu);
    uint32_t d1 = d0 & 0x0001FFFFu;

    wr32(m, a5 + 0x1BB0u, d1);
    d0 &= 0xFFFE0000u;
    wr32(m, a5 + 0x1BDCu, d0);
    wr32(m, a5 + 0x1BE0u, 0x00020000u);
    r->d[0] = d0;
    r->d[1] = d1;
}

/* 0x0C76EA: claim the next free word slot of the A5+0x1B1C ring (16 probes,
 * stride 4, mask 0x3C from A5+0x1CAC) and publish it at A5+0x1ADC[n] with
 * n = ++A5+0x1CAE. Returns 0 when full (Z set), else 1; A0 is left on the slot
 * (on the ring base when full) and the movem restores D0/D1/A1. */
static uint32_t ea_slot_alloc(const f3mem_t *m, uint32_t a5, uint32_t *a0out)
{
    uint32_t base = a5 + 0x1B1Cu;
    uint16_t d1 = rd16(m, a5 + 0x1CACu);
    unsigned tries;

    for (tries = 0; tries <= 0x0Fu; ++tries) {
        d1 = (uint16_t)((uint16_t)(d1 + 4u) & 0x003Cu);
        if (rd16(m, base + (uint32_t)(int32_t)(int16_t)d1) == 0u) {
            uint16_t n;

            wr16(m, a5 + 0x1CACu, d1);
            wr16(m, a5 + 0x1CAEu, (uint16_t)(rd16(m, a5 + 0x1CAEu) + 1u));
            n = rd16(m, a5 + 0x1CAEu);
            wr32(m, a5 + 0x1ADCu + (uint32_t)(int32_t)(int16_t)n * 4u,
                 base + (uint32_t)(int32_t)(int16_t)d1);
            *a0out = base + (uint32_t)(int32_t)(int16_t)d1;   /* 0x0C7714 lea (a0,d1.w),a0 */
            return 1u;
        }
    }
    *a0out = base;                                   /* 0x0C76F0 lea $1b1c(a5),a0 */
    return 0u;
}

/* The 16-word record list at 0x41D924 scanned by the main loop. */
static int ea_in_bounds(const f3mem_t *m, uint16_t v)
{
    /* 0x0C1C40 cmp2.w (0x0C1BD6): word bounds {0x0002, 0xFFF0}, signed. */
    int16_t lo = (int16_t)rd16(m, 0x000C1BD8u);   /* the pair sits at 0xC1BD8/0xC1BDA: {-16, 20} */
    int16_t hi = (int16_t)rd16(m, 0x000C1BDAu);

    return (int16_t)v >= lo && (int16_t)v <= hi;
}

static int ea_0c1bdc_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0], a1 = r->a[1];

    if ((int16_t)rd16(m, a4 + 0x86u) < 0)           /* 0x0C1BDC tst.w/bmi */
        return 0;

    d0 = set_word(d0, (uint16_t)(rd16(m, a4 + 0x0F4u) + rd16(m, a4 + 0x0A4u)
                                 - 1u));            /* 0x0C1BE2..0C1BEA */
    if ((uint16_t)d0 != rd16(m, a4 + 0x66u))        /* 0x0C1BEC cmp.w/bne */
        return 0;

    d0 = ea_flag_clear_word(m, d0, a4);             /* 0x0C1BF4 jsr 0x0C2904 */
    if ((uint16_t)d0 == 0u)                         /* 0x0C1BFA beq */
        return 0;

    d0 = set_word(d0, rd16(m, 0x0041D920u));        /* 0x0C1BFC move.w */
    if ((int16_t)(uint16_t)d0 < 0)                  /* 0x0C1C02 bmi */
        return 0;

    a1 = 0x0041D924u;                               /* 0x0C1C04 */
    d2 = set_word(d2, (uint16_t)(rd16(m, a4 + 0x0A4u) + rd16(m, a4 + 0x0DCu)));

    for (;;) {
        a0 = rd32(m, a1);                           /* 0x0C1C12 movea.l (a1)+,a0 */
        a1 += 4u;
        if ((int8_t)rd8(m, a0) < 0) {               /* 0x0C1C14 tst.b/bpl */
            uint32_t box = rd32(m, a0 + 0x12u);

            d1 = set_word(d1, rd16(m, box - 0x06u)); /* 0x0C1C18 */
            d1 = set_word(d1, (uint16_t)(d1 + rd16(m, a0 + 0x0Cu)));
            d1 = set_word(d1, (uint16_t)(d1 - d2));
            d1 = set_word(d1, (uint16_t)(d1 + 2u));  /* 0x0C1C26 addq.w #2 */
            if ((uint16_t)d1 == 0u) {                /* 0x0C1C28 bne */
                d1 = set_word(d1, (uint16_t)(rd16(m, a4 + 0x0A0u)
                                             + rd16(m, a4 + 0x0E2u)));
                d1 = set_word(d1, (uint16_t)(d1 - rd16(m, box - 0x0Cu)));
                d1 = set_word(d1, (uint16_t)(d1 - rd16(m, a0 + 0x0Au)));
                if (ea_in_bounds(m, (uint16_t)d1))   /* 0x0C1C40 bcc 0x0C1C50 */
                    goto hit;
            }
        }
        d0 = set_word(d0, (uint16_t)(d0 - 1u));      /* 0x0C1C48 dbra d0 */
        if ((uint16_t)d0 == 0xFFFFu)
            break;
    }
    r->d[0] = 0u;                                    /* 0x0C1C4C moveq #0,d0 */
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4u;
    return 0;

hit:
    /* 0x0C1C50: consume the record. */
    wr8(m, a0, (uint8_t)(rd8(m, a0) & 0x03u));
    if ((int16_t)rd16(m, a0 + 0x08u) >= 2) {         /* 0x0C1C54 blt 0x0C1C9C */
        wr16(m, a5 + 0x1C22u, 0u);                   /* 0x0C1C5C */
        wr16(m, a5 + 0x1C14u, 0u);                   /* 0x0C1C60 */
        if ((int16_t)rd16(m, a0 + 0x08u) == 3)       /* 0x0C1C64 bne */
            wr8(m, a5 + 0x1BC2u, 0xFFu);             /* 0x0C1C6C st.b */

        d0 = set_word(d0, rd16(m, a5 - 0x6104u));    /* 0x0C1C70 */
        a1 = 0x000C1CF0u;                            /* 0x0C1C74 lea $c1cf0(pc),a1 */
        if (rd32(m, 0x000C1CF0u
                    + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u) != 0u) {
            a1 = rd32(m, 0x000C1CF0u
                         + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u);
            /* 0x0C1C98..0x0C1C84: walk the -1 terminated long list. */
            for (;;) {
                d0 = rd32(m, a1);
                a1 += 4u;
                if ((int32_t)d0 < 0)
                    break;
                if ((uint16_t)d0 != rd16(m, a5 + 0x1C02u))
                    continue;
                d0 = set_word(d0, 0u);
                if ((int32_t)d0 < (int32_t)rd32(m, a5 + 0x1BACu))
                    continue;
                r->d[0] = d0;                        /* 0x0C1C92 bsr 0x0C1D48 */
                ea_rebase_scroll(m, r, a5);
                d0 = r->d[0];
                d1 = r->d[1];
                break;
            }
        }
    }

    if ((int16_t)rd16(m, a0 + 0x08u) == 3) {         /* 0x0C1C9C beq 0x0C1C4C */
        r->d[0] = 0u;
        r->d[1] = d1;
        r->d[2] = d2;
        r->a[0] = a0;
        r->a[1] = a1;
        r->a[7] = sp + 4u;
        return 0;
    }

    wr32(m, a4 + 0x03Eu, a0);                        /* 0x0C1CA4 */
    wr32(m, a4 + 0x042u, 0u);                        /* 0x0C1CA8 */
    wr16(m, a4 + 0x046u, 0u);                        /* 0x0C1CAC */
    wr16(m, a4 + 0x048u, 0u);                        /* 0x0C1CB0 */
    wr16(m, a4 + 0x04Au, 0u);                        /* 0x0C1CB4 */
    wr32(m, a4 + 0x0C2u, 0u);                        /* 0x0C1CB8 */
    wr32(m, a4 + 0x0C6u, 0u);                        /* 0x0C1CBC */

    if (rd16(m, a4 + 0x04u) == 0u) {                 /* 0x0C1CC0 bne */
        if (ea_slot_alloc(m, a5, &a0) != 0u) {        /* 0x0C1CC6 beq */
            wr16(m, a0 + 0x02u, 0x0072u);            /* 0x0C1CCE */
            wr16(m, a0, 1u);                         /* 0x0C1CD4 */
        }
    } else {
        if (ea_slot_alloc(m, a5, &a0) != 0u) {        /* 0x0C1CDA beq */
            wr16(m, a0 + 0x02u, 0x00C8u);            /* 0x0C1CE2 */
            wr16(m, a0, 1u);                         /* 0x0C1CE8 */
        }
    }

    r->d[0] = 0xFFFFFFFFu;                           /* 0x0C1CEC moveq #0xff,d0 */
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4u;
    return 0;
}

/* 0x0C1BDC leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_0C1BDC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_0c1bdc_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
