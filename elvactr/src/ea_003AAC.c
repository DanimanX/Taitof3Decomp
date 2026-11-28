/* ROM 0x003AAC: task step for the "screen-enter" object state - refresh the
 * object's box words (+0x98..+0x9E), test the +0x46/+0x4A origin against the
 * box at A5-0x60DE, queue a render record into the pool slot picked by
 * +0x4E & 7 (when a slot is free), then call 0x004856 to update the sprite
 * block and finish in the tail at 0x003A72 (re-arm the object at 0x3A7A). */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* 0x004856: copy the +0x70..+0x8A box to the sprite block at *(A4+4) and add
 * the +0x46/+0x4A origin. Entered by jsr, so it pops its own return address. */
static void Sub_004856(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0, d0, d1;

    d0 = rd32(m, a4 + 0x04u);                    /* 0x004856 move.l $4(a4),d0 */
    if (d0 == 0u) {                              /* 0x00485A beq.w $48F4 */
        r->d[0] = d0;
        r->a[7] += 4u;                           /* 0x0048F4 rts */
        return;
    }
    a0 = d0;                                     /* 0x00485E movea.l d0,a0 */

    if ((int16_t)rd16(m, a4 + 0x00ACu) != 0) {   /* 0x004860 tst.w $ac(a4) */
        wr16(m, a4 + 0x00A8u, rd16(m, a4 + 0x0088u)); /* 0x004876 */
        d0 = wset(d0, rd16(m, a4 + 0x0072u));    /* 0x00487C */
        d1 = wset(r->d[1], rd16(m, a4 + 0x007Cu)); /* 0x004880 */
    } else {
        wr16(m, a4 + 0x00A8u, rd16(m, a4 + 0x0086u)); /* 0x004866 */
        d0 = wset(d0, rd16(m, a4 + 0x0070u));    /* 0x00486C */
        d1 = wset(r->d[1], rd16(m, a4 + 0x007Au)); /* 0x004870 */
    }

    wr16(m, a0 + 0x0u, (uint16_t)d0);            /* 0x004884 move.w d0,(a0) */
    d0 = wset(d0, (uint16_t)(d0 + rd16(m, a4 + 0x0076u))); /* 0x004886/0x00488A */
    wr16(m, a0 + 0x2u, (uint16_t)d0);
    d0 = wset(d0, rd16(m, a4 + 0x0074u));        /* 0x00488E */
    wr16(m, a0 + 0x4u, (uint16_t)d0);            /* 0x004892 */
    d0 = wset(d0, (uint16_t)(d0 + rd16(m, a4 + 0x0078u))); /* 0x004896/0x00489A */
    wr16(m, a0 + 0x6u, (uint16_t)d0);
    wr16(m, a0 + 0x8u, (uint16_t)d1);            /* 0x00489E */
    d1 = wset(d1, (uint16_t)(d1 + rd16(m, a4 + 0x0080u))); /* 0x0048A2/0x0048A6 */
    wr16(m, a0 + 0xAu, (uint16_t)d1);
    d0 = wset(d0, rd16(m, a4 + 0x007Eu));        /* 0x0048AA */
    wr16(m, a0 + 0xCu, (uint16_t)d0);            /* 0x0048AE */
    d0 = wset(d0, (uint16_t)(d0 + rd16(m, a4 + 0x0082u))); /* 0x0048B2/0x0048B6 */
    wr16(m, a0 + 0xEu, (uint16_t)d0);
    wr16(m, a4 + 0x00AAu, rd16(m, a4 + 0x008Au)); /* 0x0048BA */

    d0 = wset(d0, (uint16_t)(rd16(m, a4 + 0x0046u) + rd16(m, a4 + 0x0052u)));
    d1 = wset(d1, (uint16_t)(rd16(m, a4 + 0x004Au) + rd16(m, a4 + 0x0054u)));
    wr16(m, a0 + 0x0u, (uint16_t)(rd16(m, a0 + 0x0u) + d0)); /* 0x0048D0 */
    wr16(m, a0 + 0x2u, (uint16_t)(rd16(m, a0 + 0x2u) + d0)); /* 0x0048D2 */
    wr16(m, a0 + 0x4u, (uint16_t)(rd16(m, a0 + 0x4u) + d1)); /* 0x0048D6 */
    wr16(m, a0 + 0x6u, (uint16_t)(rd16(m, a0 + 0x6u) + d1)); /* 0x0048DA */
    wr16(m, a0 + 0x8u, (uint16_t)(rd16(m, a0 + 0x8u) + d0)); /* 0x0048DE */
    wr16(m, a0 + 0xAu, (uint16_t)(rd16(m, a0 + 0xAu) + d0)); /* 0x0048E2 */
    wr16(m, a0 + 0xCu, (uint16_t)(rd16(m, a0 + 0xCu) + d1)); /* 0x0048E6 */
    wr16(m, a0 + 0xEu, (uint16_t)(rd16(m, a0 + 0xEu) + d1)); /* 0x0048EA */
    wr8(m, a0 + 0x13u, 1u);                      /* 0x0048EE move.b #1,$13(a0) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;                               /* 0x0048F4 rts */
}

/* 0x003A72: store 0x3A7A into (A4) (re-arm the object at 0x3A7A) and return to
 * the task caller. */
static void Tail_003A72(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = 0x00003A7Au;                       /* 0x003A72 lea $3A7A(pc),a6 */
    wr32(m, r->a[4], 0x00003A7Au);               /* 0x003A76 move.l a6,(a4) */
    r->a[7] += 4u;                               /* 0x003A78 rts */
}

/* cmp2.w: signed compare of v against the bounds pair {lo, hi} at addr;
 * C set (=bcs taken) when v is outside. */
static int out_of_bounds(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr), hi = (int16_t)rd16(m, addr + 2u);
    return (int16_t)v < lo || (int16_t)v > hi;
}

int Ea_003AAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a1, a2 = r->a[2];

    wr16(m, a4 + 0x00AEu, 0u);                   /* 0x003AAC clr.w $ae(a4) */

    if ((int16_t)rd16(m, a4 + 0x00B2u) != 0) {   /* 0x003AB0 tst.w $b2(a4) */
        Tail_003A72(m, r);                       /* 0x003AB4 bne.w $3B92 */
        return 0;
    }

    if ((int16_t)rd16(m, a4 + 0x00ACu) != 0)     /* 0x003AB8 tst.w $ac(a4) */
        d0 = wset(d0, rd16(m, a4 + 0x0072u));    /* 0x003AC4 move.w $72(a4),d0 */
    else
        d0 = wset(d0, rd16(m, a4 + 0x0070u));    /* 0x003ABE move.w $70(a4),d0 */
    wr16(m, a4 + 0x0098u, (uint16_t)d0);         /* 0x003AC8 */
    d0 = wset(d0, (uint16_t)(d0 + rd16(m, a4 + 0x0076u))); /* 0x003ACC */
    wr16(m, a4 + 0x009Au, (uint16_t)d0);         /* 0x003AD0 */
    d0 = wset(d0, rd16(m, a4 + 0x0074u));        /* 0x003AD4 */
    wr16(m, a4 + 0x009Eu, (uint16_t)d0);         /* 0x003AD8 */
    d0 = wset(d0, (uint16_t)(d0 - rd16(m, a4 + 0x0078u))); /* 0x003ADC */
    wr16(m, a4 + 0x009Cu, (uint16_t)d0);         /* 0x003AE0 */

    d0 = wset(d0, rd16(m, a4 + 0x0046u));        /* 0x003AE4 */
    d1 = wset(d1, rd16(m, a4 + 0x004Au));        /* 0x003AE8 */
    d0 = wset(d0, (uint16_t)(d0 + rd16(m, a4 + 0x0052u))); /* 0x003AEC */
    d1 = wset(d1, (uint16_t)(d1 + rd16(m, a4 + 0x0054u))); /* 0x003AF0 */
    d0 = wset(d0, (uint16_t)(d0 - rd16(m, a5 + 0x1BC4u))); /* 0x003AF4 */
    d1 = wset(d1, (uint16_t)(d1 - rd16(m, a5 + 0x1BC6u))); /* 0x003AF8 */

    a1 = rd32(m, a4 + 0x08u);                    /* 0x003AFC movea.l $8(a4),a1 */
    d3 = wset(d3, rd16(m, a1 + 0x0u));           /* 0x003B00 move.w (a1),d3 */
    d2 = wset(d2, rd16(m, a1 + 0x2u));           /* 0x003B02 move.w $2(a1),d2 */
    d2 = wset(d2, (uint16_t)(d2 + 1u));          /* 0x003B06 addq.w #1,d2 */
    d3 = wset(d3, (uint16_t)(d3 + 1u));          /* 0x003B08 addq.w #1,d3 */
    d2 = wset(d2, (uint16_t)(d2 << 4));          /* 0x003B0A lsl.w #4,d2 */
    d3 = wset(d3, (uint16_t)(d3 << 4));          /* 0x003B0C lsl.w #4,d3 */

    wr32(m, a5 - 0x60DEu, 0x140u);               /* 0x003B0E move.l #$140,-$60de(a5) */
    wr32(m, a5 - 0x60DAu, 0xE8u);                /* 0x003B16 move.l #$e8,-$60da(a5) */
    wr16(m, a5 - 0x60DEu, (uint16_t)(rd16(m, a5 - 0x60DEu) - d2)); /* 0x003B1E */
    wr16(m, a5 - 0x60DAu, (uint16_t)(rd16(m, a5 - 0x60DAu) - d3)); /* 0x003B22 */
    wr16(m, a5 - 0x60DCu, (uint16_t)(rd16(m, a5 - 0x60DCu) + d2)); /* 0x003B26 */
    wr16(m, a5 - 0x60D8u, (uint16_t)(rd16(m, a5 - 0x60D8u) + d3)); /* 0x003B2A */

    if (!out_of_bounds(m, a5 - 0x60DEu, (uint16_t)d0) &&   /* 0x003B2E/0x003B34 */
        !out_of_bounds(m, a5 - 0x60DAu, (uint16_t)d1)) {   /* 0x003B38/0x003B3E */
        d2 = wset(d2, (uint16_t)(d2 + 1u));      /* 0x003B42 addq.w #1,d2 */
        d3 = wset(d3, (uint16_t)(d3 + 1u));      /* 0x003B44 addq.w #1,d3 */
        d2 = wset(d2, (uint16_t)(d2 >> 1));      /* 0x003B46 lsr.w #1,d2 */
        d0 = wset(d0, (uint16_t)(d0 - d2));      /* 0x003B48 sub.w d2,d0 */
        d1 = wset(d1, (uint16_t)(d1 - d3));      /* 0x003B4A sub.w d3,d1 */
        d2 = wset(d2, rd16(m, a4 + 0x004Eu));    /* 0x003B4C move.w $4e(a4),d2 */
        d2 = wset(d2, (uint16_t)(d2 & 7u));      /* 0x003B50 andi.w #7,d2 */
        a2 = a5 + 0x1CF0u;                       /* 0x003B54 lea $1cf0(a5),a2 */
        a2 = a2 + (uint32_t)((int32_t)(int16_t)d2 * 2); /* 0x003B58 (a2,d2.w*2) */
        if ((int16_t)rd16(m, a2) != 0) {         /* 0x003B5C tst.w (a2) */
            wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u));     /* 0x003B60 subq.w #1,(a2) */
            a2 = a5 + 0x1D00u;                   /* 0x003B62 lea $1d00(a5),a2 */
            a2 = a2 + (uint32_t)((int32_t)(int16_t)d2 * 4); /* 0x003B66 */
            d2 = a2;                             /* 0x003B6A move.l a2,d2 */
            a2 = rd32(m, a2);                    /* 0x003B6C movea.l (a2),a2 */
            a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x00CEu));  /* 0x003B6E */
            a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x00ACu));  /* 0x003B72 */
            a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x0096u));  /* 0x003B76 */
            a2 -= 2u; wr16(m, a2, (uint16_t)d1);           /* 0x003B7A */
            a2 -= 2u; wr16(m, a2, (uint16_t)d0);           /* 0x003B7C */
            a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x00D0u));  /* 0x003B7E */
            a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x0084u));  /* 0x003B82 */
            a2 -= 4u; wr32(m, a2, a1);                     /* 0x003B86 */
            wr32(m, d2, a2);                               /* 0x003B88 */
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[1] = a1;
    r->a[2] = a2;

    push_long(m, r, 0x003B92u);                  /* 0x003B8C jsr $4856 */
    Sub_004856(m, r);

    Tail_003A72(m, r);                           /* 0x003B92 bra.w $3A72 */
    return 0;
}
