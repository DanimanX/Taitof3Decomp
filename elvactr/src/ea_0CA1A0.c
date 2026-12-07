/* ROM 0x0CA1A0: clear the 0x616000 tile block through 0x0C66BC, allocate the
 * four 0x408ADC / fourteen 0x409B1C object slots, fill the 0x626200 word plane
 * with 0xEE77 and advance the stage counter at A5+0x1C64. */
#include "ea_auto.h"

/* 0x0C66BC: blit a rectangle of longs from (a0) into the 0x616000 text block
 * at (a1 + d4), XOR-masking with the high field of the flags argument. */
static void h_0C66BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 36u;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d5 = r->d[5], d6 = r->d[6];
    uint32_t a0, a1;

    r->a[7] = sp;                                   /* 0x0C66BC movem.l d0-d6/a0-a1 */
    wr32(m, sp + 0u, d0);
    wr32(m, sp + 4u, d1);
    wr32(m, sp + 8u, d2);
    wr32(m, sp + 12u, d3);
    wr32(m, sp + 16u, r->d[4]);
    wr32(m, sp + 20u, d5);
    wr32(m, sp + 24u, d6);
    wr32(m, sp + 28u, r->a[0]);
    wr32(m, sp + 32u, r->a[1]);

    a0 = rd32(m, sp + 0x28u);                       /* 0x0C66C0 */
    a1 = rd32(m, sp + 0x2Cu);                       /* 0x0C66C4 */
    d1 = set_word(d1, rd16(m, sp + 0x32u));         /* 0x0C66C8 */
    d6 = rd32(m, sp + 0x34u) & 0x03FF0000u;         /* 0x0C66CC..0x0C66D0 */

    d3 = set_word(d3, rd16(m, a0));                 /* 0x0C66D6 */
    a0 += 2u;
    d2 = rd32(m, a0);                               /* 0x0C66D8 */
    d2 = set_word(d2, rd16(m, a0));                 /* 0x0C66DA */
    a0 += 2u;
    d2 -= 0x00010001u;                              /* 0x0C66DC */
    d3 = set_word(d3, (uint16_t)(d3 - 1u));         /* 0x0C66E2 */

    for (;;) {
        d0 = set_word(d0, rd16(m, sp + 0x30u));     /* 0x0C66E4 */
        for (;;) {
            uint32_t d4 = ((d1 & 0x1Fu) << 8) | ((d0 & 0x3Fu) << 2); /* bfins */
            uint32_t d5n;

            d5n = rd32(m, a0);                      /* 0x0C66F2 */
            a0 += 4u;
            d5n ^= d6;
            wr32(m, a1 + (uint32_t)(int32_t)(int16_t)(d4 & 0xFFFFu), d5n);
            d0 = set_word(d0, (uint16_t)(d0 + 1u)); /* 0x0C66FA */
            d2 = set_word(d2, (uint16_t)(d2 - 1u)); /* 0x0C66FC dbra */
            if ((d2 & 0xFFFFu) != 0xFFFFu)
                continue;
            break;
        }
        d2 = set_word(d2, (uint16_t)(d2 >> 16));    /* 0x0C6700..0x0C6704 */
        d1 = set_word(d1, (uint16_t)(d1 + 1u));     /* 0x0C6706 */
        d3 = set_word(d3, (uint16_t)(d3 - 1u));     /* 0x0C6708 dbra */
        if ((d3 & 0xFFFFu) == 0xFFFFu)
            break;
    }

    r->d[0] = rd32(m, sp + 0u);                     /* 0x0C670C movem.l (a7)+ */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->d[4] = rd32(m, sp + 16u);
    r->d[5] = rd32(m, sp + 20u);
    r->d[6] = rd32(m, sp + 24u);
    r->a[0] = rd32(m, sp + 28u);
    r->a[1] = rd32(m, sp + 32u);
    r->a[7] = sp + 40u;                             /* pop save area + rts */
}

/* 0x0C7870: find a free 0x100-byte slot in A5+0xADC; returns the slot number
 * in D0.w (0 when the sixteen slots are full). */
static uint16_t h_0C7870(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = 15u;
    uint32_t a0 = a5 + 0x0ADCu;
    uint32_t d1 = set_word(r->d[1], rd16(m, a5 + 0x1CA8u));

    for (;;) {
        d1 = set_word(d1, (uint16_t)(d1 + 0x100u));  /* 0x0C787A */
        d1 = set_word(d1, d1 & 0x0F00u);             /* 0x0C787E */
        if (rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(d1 & 0xFFFFu)) == 0)
            break;                                   /* 0x0C7882 beq */
        d0 = set_word(d0, (uint16_t)(d0 - 1u));      /* 0x0C7888 dbra */
        if ((d0 & 0xFFFFu) == 0xFFFFu) {
            r->d[0] = set_word(r->d[0], 0u);         /* 0x0C788C moveq #0,d0 */
            r->d[1] = d1;
            r->a[0] = a0;
            return 0;                                /* Z=1 -> beq taken */
        }
    }
    wr16(m, a5 + 0x1CA8u, (uint16_t)d1);             /* 0x0C7890 */
    a0 += (uint32_t)(int32_t)(int16_t)(d1 & 0xFFFFu);
    wr16(m, a5 + 0x1CAAu, (uint16_t)(rd16(m, a5 + 0x1CAAu) + 1u));
    d0 = set_word(d0, rd16(m, a5 + 0x1CAAu));
    {
        uint32_t a1 = a5 + 0x0A9Cu;
        wr32(m, a1 + (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu) * 4u, a0);
        r->a[1] = a1;
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    return 1;                    /* 0x0C78A4 move.l a0,(a1,d0.w*4): Z=0 */
}

/* 0x0C76EA: find a free 4-byte slot in A5+0x1B1C; returns the slot number in
 * D0.w (0 when the sixteen slots are full). D0/D1/A1 are saved and restored. */
static uint16_t h_0C76EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7] - 12u;
    uint32_t d0e = r->d[0], d1e = r->d[1], a1e = r->a[1];
    uint32_t d0 = 15u;
    uint32_t a0 = a5 + 0x1B1Cu;
    uint32_t d1 = set_word(r->d[1], rd16(m, a5 + 0x1CACu));
    uint16_t ret;

    r->a[7] = sp;                                   /* 0x0C76EA movem.l d0-d1/a1 */
    wr32(m, sp + 0u, d0e);
    wr32(m, sp + 4u, d1e);
    wr32(m, sp + 8u, a1e);

    for (;;) {
        d1 = set_word(d1, (uint16_t)(d1 + 4u));      /* 0x0C76F8 */
        d1 = set_word(d1, d1 & 0x3Cu);               /* 0x0C76FA */
        if (rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(d1 & 0xFFFFu)) == 0)
            break;                                   /* 0x0C76FE beq */
        d0 = set_word(d0, (uint16_t)(d0 - 1u));      /* 0x0C7704 dbra */
        if ((d0 & 0xFFFFu) == 0xFFFFu) {
            r->d[0] = d0e;                           /* 0x0C7708 movem.l (a7)+ */
            r->d[1] = d1e;
            r->a[1] = a1e;
            r->a[7] = sp + 16u;
            r->d[0] = 0u;                            /* 0x0C770C moveq #0,d0 */
            return 0;                                /* Z=1 -> beq taken */
        }
    }
    wr16(m, a5 + 0x1CACu, (uint16_t)d1);             /* 0x0C7710 */
    a0 += (uint32_t)(int32_t)(int16_t)(d1 & 0xFFFFu);
    wr16(m, a5 + 0x1CAEu, (uint16_t)(rd16(m, a5 + 0x1CAEu) + 1u));
    d0 = set_word(d0, rd16(m, a5 + 0x1CAEu));
    {
        uint32_t a1 = a5 + 0x1ADCu;
        wr32(m, a1 + (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu) * 4u, a0);
        r->a[1] = a1;
    }
    ret = (uint16_t)d0;
    r->d[0] = d0e;                                   /* 0x0C7728 movem.l (a7)+ */
    r->d[1] = d1e;
    r->a[1] = a1e;
    r->a[7] = sp + 16u;                              /* pop save area + rts */
    r->a[0] = a0;
    (void)ret;
    return 1;                    /* 0x0C7724 move.l a0,(a1,d0.w*4): Z=0 */
}

/* 0x0C92A8: fill 0xE8 words at 0x626230 with D0.w, or 0x626200 when
 * A5-0x7EC2 is non-zero. */
static void h_0C92A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t d1 = set_word(r->d[1], 0x00E7u);
    uint32_t a0 = 0x626230u;

    if (rd16(m, a5 - 0x7EC2u) != 0)
        a0 = 0x626200u;
    for (;;) {
        wr16(m, a0, (uint16_t)d0);                   /* 0x0C92BE */
        a0 += 2u;
        d1 = set_word(d1, (uint16_t)(d1 - 1u));      /* 0x0C92C0 dbra */
        if ((d1 & 0xFFFFu) == 0xFFFFu)
            break;
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;                                   /* 0x0C92C4 rts */
}

/* 0x0CAD38: stage-intro handler; records the two threshold flags and queues
 * the handler pointer at 0x0CADE0[index] when A5+0x1CF0 is armed. */
static void h_0CAD38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = set_word(r->d[0], rd16(m, a5 + 0x1C64u));
    uint32_t d2;

    if ((int16_t)(d0 & 0xFFFFu) < 0)
        goto cadd8;                                  /* 0x0CAD3C bmi.w */
    d0 = set_word(d0, (uint16_t)(d0 >> 1));          /* 0x0CAD40 */
    if ((uint16_t)d0 > 0x0011u) {                    /* 0x0CAD46 bhi.w */
        wr8(m, a5 + 0x1C63u, 0xFFu);                 /* 0x0CADDA st.b */
        r->d[0] = d0;
        r->a[7] += 4u;                               /* 0x0CADDE rts */
        return;
    }
    if ((uint16_t)d0 > 0x0003u)                      /* 0x0CAD4E bhi.b */
        goto cada8;

    d2 = set_word(r->d[2], rd16(m, a5 + 0x1C64u));   /* 0x0CAD50 */
    d2 = set_word(d2, (uint16_t)(d2 + 1u));
    d2 = set_word(d2, (uint16_t)(d2 << 4));
    if ((int16_t)rd16(m, a5 - 0x0840u) >= 0)         /* 0x0CAD58 bpl */
        goto cad80;
    if (rd8(m, a5 + 0x1C68u) != 0)                   /* 0x0CAD5E bne */
        goto cad80;
    {
        uint32_t d1 = set_word(r->d[1], rd16(m, a5 - 0x0788u));
        d1 = set_word(d1, (uint16_t)(d1 - rd16(m, a5 + 0x1BC4u)));
        r->d[1] = d1;
        if ((int16_t)(d1 & 0xFFFFu) > (int16_t)(d2 & 0xFFFFu))
            goto cad80;                              /* 0x0CAD6E bgt */
    }
    wr8(m, a5 + 0x1C68u, 0xFFu);                     /* 0x0CAD70 st.b */
    wr16(m, a5 - 0x001Cu, 0x0101u);
    wr16(m, a5 - 0x001Au, 0xFFFFu);

cad80:
    if ((int16_t)rd16(m, a5 + 0x009Cu) >= 0)         /* 0x0CAD80 bpl */
        goto cada8;
    if (rd8(m, a5 + 0x1C69u) != 0)                   /* 0x0CAD86 bne */
        goto cada8;
    {
        uint32_t d1 = set_word(r->d[1], rd16(m, a5 + 0x0154u));
        d1 = set_word(d1, (uint16_t)(d1 - rd16(m, a5 + 0x1BC4u)));
        r->d[1] = d1;
        if ((int16_t)(d1 & 0xFFFFu) > (int16_t)(d2 & 0xFFFFu))
            goto cada8;                              /* 0x0CAD96 bgt */
    }
    wr8(m, a5 + 0x1C69u, 0xFFu);                     /* 0x0CAD98 st.b */
    wr16(m, a5 + 0x08C0u, 0x0101u);
    wr16(m, a5 + 0x08C2u, 0xFFFFu);

cada8:
    {
        uint32_t a1 = rd32(m, 0x0CADE0u +
                           (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu) * 4u);
        uint32_t a0;

        if (rd16(m, a5 + 0x1CF0u) == 0)              /* 0x0CADB0 beq */
            goto cadd8;
        a0 = rd32(m, a5 + 0x1D00u);                  /* 0x0CADB6 */
        a0 -= 2u; wr16(m, a0, 0u);                   /* clr.w -(a0) */
        a0 -= 2u; wr16(m, a0, 0u);
        a0 -= 2u; wr16(m, a0, 0x003Eu);
        a0 -= 2u; wr16(m, a0, 0x0028u);
        a0 -= 2u; wr16(m, a0, 0u);
        a0 -= 2u; wr16(m, a0, 0u);
        a0 -= 2u; wr16(m, a0, 0u);
        a0 -= 4u; wr32(m, a0, a1);                   /* move.l a1,-(a0) */
        wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
        wr32(m, a5 + 0x1D00u, a0);
        r->a[0] = a0;
    }

cadd8:
    r->d[0] = d0;
    r->a[7] += 4u;                                   /* 0x0CADD8 rts */
}

static int ea_0ca1a0_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 + 0x1BDAu, 0xFFu);                     /* 0x0CA1A0 st.b */
    wr16(m, a5 + 0x1C64u, 0xFFF0u);                  /* 0x0CA1A4 */

    push_word(m, r, 0x0076u);                        /* 0x0CA1AA */
    push_word(m, r, 0x0000u);                        /* 0x0CA1AE */
    push_word(m, r, 0xFFC6u);                        /* 0x0CA1B2 */
    push_long(m, r, 0x00616000u);                    /* 0x0CA1B6 */
    push_long(m, r, 0x0005D0AAu);                    /* 0x0CA1BC */
    push_long(m, r, 0x0CA1C6u);                      /* 0x0CA1C2 bsr */
    h_0C66BC(m, r);
    r->a[7] += 14u;                                  /* 0x0CA1C6 lea 0xe(a7),a7 */

    push_long(m, r, 0x0CA1CEu);                      /* 0x0CA1CA bsr */
    if (h_0C7870(m, r) != 0) {
        uint32_t a0 = r->a[0];
        wr16(m, a0 + 0x0u, 0x0014u);                 /* 0x0CA1D0 */
        wr32(m, a0 + 0x06u, 0x000CA98Cu);
        wr32(m, a0 + 0x0Au, 0x0001CAF2u);
        wr32(m, a0 + 0x0Eu, 0x00001980u);
        wr16(m, a0 + 0x04u, 0xFFFFu);
        wr16(m, a0 + 0x02u, 0xFFFFu);
    }
    push_long(m, r, 0x0CA1FCu);                      /* 0x0CA1F8 bsr */
    if (h_0C7870(m, r) != 0) {
        uint32_t a0 = r->a[0];
        wr16(m, a0 + 0x0u, 0x0014u);
        wr32(m, a0 + 0x06u, 0x000CAA0Cu);
        wr32(m, a0 + 0x0Au, 0x0001E2F2u);
        wr32(m, a0 + 0x0Eu, 0x00001A00u);
        wr16(m, a0 + 0x04u, 0xFFFFu);
        wr16(m, a0 + 0x02u, 0xFFFFu);
    }
    push_long(m, r, 0x0CA22Au);                      /* 0x0CA226 bsr */
    if (h_0C7870(m, r) != 0) {
        uint32_t a0 = r->a[0];
        wr16(m, a0 + 0x0u, 0x0014u);
        wr32(m, a0 + 0x06u, 0x000CAA8Cu);
        wr32(m, a0 + 0x0Au, 0x0001E272u);
        wr32(m, a0 + 0x0Eu, 0x00001B80u);
        wr16(m, a0 + 0x04u, 0xFFFFu);
        wr16(m, a0 + 0x02u, 0xFFFFu);
    }
    push_long(m, r, 0x0CA258u);                      /* 0x0CA254 bsr */
    if (h_0C7870(m, r) != 0) {
        uint32_t a0 = r->a[0];
        wr16(m, a0 + 0x0u, 0x0014u);
        wr32(m, a0 + 0x06u, 0x000CAB0Cu);
        wr32(m, a0 + 0x0Au, 0x0001CA72u);
        wr32(m, a0 + 0x0Eu, 0x00001C00u);
        wr16(m, a0 + 0x04u, 0xFFFFu);
        wr16(m, a0 + 0x02u, 0xFFFFu);
    }

#define EA_SLOT76(group, count, ret)                              \
    push_long(m, r, (ret));                                       \
    if (h_0C76EA(m, r) != 0) {                                    \
        uint32_t a0 = r->a[0];                                    \
        wr16(m, a0 + 0x02u, (group));                             \
        wr16(m, a0 + 0x00u, (count));                             \
    }
    EA_SLOT76(0x0016u, 0x0006u, 0x0CA286u)                      /* 0x0CA282 */
    EA_SLOT76(0x0016u, 0x0009u, 0x0CA296u)                      /* 0x0CA292 */
    EA_SLOT76(0x0016u, 0x000Cu, 0x0CA2A6u)                      /* 0x0CA2A2 */
    EA_SLOT76(0x0016u, 0x000Fu, 0x0CA2B6u)                      /* 0x0CA2B2 */
    EA_SLOT76(0x0016u, 0x0012u, 0x0CA2C6u)                      /* 0x0CA2C2 */
    EA_SLOT76(0x0016u, 0x0015u, 0x0CA2D6u)                      /* 0x0CA2D2 */
    EA_SLOT76(0x0016u, 0x0018u, 0x0CA2E6u)                      /* 0x0CA2E2 */
    EA_SLOT76(0x0015u, 0x0005u, 0x0CA2F6u)                      /* 0x0CA2F2 */
    EA_SLOT76(0x0015u, 0x0008u, 0x0CA306u)                      /* 0x0CA302 */
    EA_SLOT76(0x0015u, 0x000Bu, 0x0CA316u)                      /* 0x0CA312 */
    EA_SLOT76(0x0015u, 0x000Eu, 0x0CA326u)                      /* 0x0CA322 */
    EA_SLOT76(0x0015u, 0x0011u, 0x0CA336u)                      /* 0x0CA332 */
    EA_SLOT76(0x0015u, 0x0014u, 0x0CA346u)                      /* 0x0CA342 */
    EA_SLOT76(0x0015u, 0x0017u, 0x0CA356u)                      /* 0x0CA352 */
#undef EA_SLOT76

    wr16(m, a5 + 0x1C60u, 0x0002u);                  /* 0x0CA362 */
    r->d[0] = set_word(r->d[0], 0xEE77u);            /* 0x0CA368 */
    push_long(m, r, 0x0CA370u);                      /* 0x0CA36C bsr */
    h_0C92A8(m, r);
    push_long(m, r, 0x0CA374u);                      /* 0x0CA370 bsr */
    h_0CAD38(m, r);

    wr16(m, a5 + 0x1C64u, (uint16_t)(rd16(m, a5 + 0x1C64u) + 1u));
    wr16(m, a5 + 0x1C46u, (uint16_t)(rd16(m, a5 + 0x1C46u) + 1u));
    wr32(m, a5 + 0x1C42u, 0x000CA386u);              /* 0x0CA37C */
    r->a[7] += 4u;                                   /* 0x0CA384 rts */
    return 0;
}

/* 0x0CA1A0 leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_0CA1A0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_0ca1a0_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
