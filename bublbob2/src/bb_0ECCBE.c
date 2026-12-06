/* ROM 0x0ECCBE: send the 11 bits of D7 (0x4800 rotated left) over the
 * bit-banged control port (0x4A0013 / 0x4A0000, helper 0x0ECEB8), then run the
 * bus reset sequence 0x0ECE4C (drops bit 4 of A5-0x7E64, clocks 0xEA7 zero
 * bits, clears A5-0x7E63 and leaves bit 4 clear).
 * Fixed: movem order (D0, D1, D7 at ascending addresses), moveq #$a sets the
 * whole D1 long, and the bsr/jsr frames of 0x0ECE4C/0x0ECEB8/0x0ECF14
 * (return addresses + rts pops) are modelled. */
#include "bb_auto.h"

/* ROM 0x0ECF14: drive D0 onto the output port 0x4A0000, wait 14 cycles and
 * restore D0. */
static void sECF14(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[0]);                  /* 0x0ECF14 move.l d0,-(a7) */
    /* 0x0ECF16 move.w d0,$4a0000.l: the ROM drives the output latch. The
     * 16-bit write's high byte lands on 0x4A0001, which on the board is the
     * separate (read-only) input port; the memory model aliases both into one
     * port image, so keep that input byte as it was. */
    uint8_t ack_in = rd8(m, 0x4A0001u);
    wr16(m, 0x4A0000u, (uint16_t)r->d[0]);
    wr8(m, 0x4A0001u, ack_in);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x000Du; /* 0x0ECF1C moveq #$d,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu; /* 0x0ECF1E dbra d0,$ecf1e */
    r->d[0] = rd32(m, r->a[7]);                /* 0x0ECF22 move.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                             /* 0x0ECF24 rts */
}

/* ROM 0x0ECEB8: one bit out (port 0x4A0013 bit 3 strobe, 0x4A0000 data, port
 * 0x4A0001 bit 0 acknowledge in D0); direction bit 2 of A5-0x7E64 follows D0. */
static void sECEB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, r->d[1]);                  /* 0x0ECEB8 movem.l d1,-(a7) */
    if ((uint16_t)r->d[0] == 0u)               /* 0x0ECEBC tst.w d0 ; bne 0x0ECED0 */
        wr8(m, a5 - 0x7E64u, (uint8_t)(rd8(m, a5 - 0x7E64u) & ~0x04u)); /* 0x0ECEC0 bclr.b #2 */
    else
        wr8(m, a5 - 0x7E64u, (uint8_t)(rd8(m, a5 - 0x7E64u) | 0x04u));  /* 0x0ECED0 bset.b #2 */
    wr8(m, 0x4A0013u, rd8(m, a5 - 0x7E64u));   /* 0x0ECEC6 / 0x0ECED6 */
    /* 0x0ECEDE nop */
    wr8(m, a5 - 0x7E64u, (uint8_t)(rd8(m, a5 - 0x7E64u) | 0x08u)); /* 0x0ECEE0 bset.b #3 */
    wr8(m, 0x4A0013u, rd8(m, a5 - 0x7E64u));   /* 0x0ECEE6 */
    push_long(m, r, 0x000ECEF0u);              /* 0x0ECEEE bsr $ecf14 */
    sECF14(m, r);
    r->d[0] = 0u;                              /* 0x0ECEF0 moveq #$0,d0 */
    if ((rd8(m, 0x4A0001u) & 0x01u) != 0u)     /* 0x0ECEF2 btst.b #0 ; beq 0x0ECEFE */
        r->d[0] = 1u;                          /* 0x0ECEFC moveq #$1,d0 */
    wr8(m, a5 - 0x7E64u, (uint8_t)(rd8(m, a5 - 0x7E64u) & ~0x08u)); /* 0x0ECEFE bclr.b #3 */
    wr8(m, 0x4A0013u, rd8(m, a5 - 0x7E64u));   /* 0x0ECF04 */
    push_long(m, r, 0x000ECF0Eu);              /* 0x0ECF0C bsr $ecf14 */
    sECF14(m, r);
    r->d[1] = rd32(m, r->a[7]);                /* 0x0ECF0E movem.l (a7)+,d1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                             /* 0x0ECF12 rts */
}

/* ROM 0x0ECE4C: bus reset: clear the direction bit 4 and A5-0x7E63, clock
 * 0xEA7 zero bits (D1 counts down), and set A5-0x7E63 = 0xFF only when the
 * acknowledge read came back 0. */
static void sECE4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] -= 8u;                             /* 0x0ECE4C movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);            /* D0 at the lower address */
    wr32(m, r->a[7] + 4u, r->d[1]);

    wr8(m, a5 - 0x7E63u, 0u);                  /* 0x0ECE50 sf.b (condition false) */
    wr8(m, a5 - 0x7E64u, (uint8_t)(rd8(m, a5 - 0x7E64u) & ~0x10u)); /* 0x0ECE54 bclr.b #4 */
    wr8(m, 0x4A0013u, rd8(m, a5 - 0x7E64u));   /* 0x0ECE5C move.b */
    r->d[0] = 0u;                              /* 0x0ECE66 moveq #$0,d0 */
    push_long(m, r, 0x000ECE68u);              /* 0x0ECE64 jsr $eceb8(pc) */
    sECEB8(m, r);
    r->d[0] = 0u;                              /* 0x0ECE68 moveq #$0,d0 */
    push_long(m, r, 0x000ECE6Eu);              /* 0x0ECE6A jsr $eceb8(pc) */
    sECEB8(m, r);
    wr8(m, a5 - 0x7E64u, (uint8_t)(rd8(m, a5 - 0x7E64u) | 0x10u)); /* 0x0ECE6E bset.b #4 */
    wr8(m, 0x4A0013u, rd8(m, a5 - 0x7E64u));   /* 0x0ECE74 move.b */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0EA6u; /* 0x0ECE7C move.w #$ea6,d1 */
    do {
        r->d[0] = 0u;                          /* 0x0ECE80 moveq #$0,d0 */
        push_long(m, r, 0x000ECE86u);          /* 0x0ECE82 jsr $eceb8(pc) */
        sECEB8(m, r);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] - 1u); /* 0x0ECE86 dbra */
    } while ((uint16_t)r->d[1] != 0xFFFFu);

    r->d[0] = 0u;                              /* 0x0ECE8A moveq #$0,d0 */
    push_long(m, r, 0x000ECE90u);              /* 0x0ECE8C jsr $eceb8(pc) */
    sECEB8(m, r);
    if ((uint16_t)r->d[0] == 0u)               /* 0x0ECE90 tst.w d0 ; bne 0x0ECE98 */
        wr8(m, a5 - 0x7E63u, 0xFFu);           /* 0x0ECE94 st.b */
    r->d[0] = 0u;                              /* 0x0ECE98 moveq #$0,d0 */
    push_long(m, r, 0x000ECE9Eu);              /* 0x0ECE9A jsr $eceb8(pc) */
    sECEB8(m, r);
    wr8(m, a5 - 0x7E64u, (uint8_t)(rd8(m, a5 - 0x7E64u) & ~0x10u)); /* 0x0ECE9E bclr.b #4 */
    wr8(m, 0x4A0013u, rd8(m, a5 - 0x7E64u));   /* 0x0ECEA4 move.b */
    r->d[0] = 0u;                              /* 0x0ECEAC moveq #$0,d0 */
    push_long(m, r, 0x000ECEB2u);              /* 0x0ECEAE jsr $eceb8(pc) */
    sECEB8(m, r);

    r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x0ECEB2 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                             /* 0x0ECEB6 rts */
}

int Bb_0ECCBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t w;

    r->a[7] -= 12u;                            /* 0x0ECCBE movem.l d0-d1/d7,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);            /* ascending: D0, D1, D7 */
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[7]);

    wr8(m, a5 - 0x7E64u, (uint8_t)(rd8(m, a5 - 0x7E64u) | 0x10u)); /* 0x0ECCC2 bset.b #4 */
    wr8(m, 0x4A0013u, rd8(m, a5 - 0x7E64u));   /* 0x0ECCC8 move.b */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0x4800u; /* 0x0ECCD0 move.w #$4800,d7 */
    r->d[1] = 0x0000000Au;                     /* 0x0ECCD4 moveq #$a,d1 (whole long) */
    do {
        w = (uint16_t)(((uint16_t)r->d[7] << 1) | ((uint16_t)r->d[7] >> 15)); /* 0x0ECCD6 rol.w #1,d7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | w;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(w & 0x0001u); /* 0x0ECCD8 / 0x0ECCDA */
        push_long(m, r, 0x000ECCE2u);          /* 0x0ECCDE jsr $eceb8(pc) */
        sECEB8(m, r);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] - 1u); /* 0x0ECCE2 dbra */
    } while ((uint16_t)r->d[1] != 0xFFFFu);

    push_long(m, r, 0x000ECCEAu);              /* 0x0ECCE6 jsr $ece4c(pc) */
    sECE4C(m, r);

    r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x0ECCEA movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                             /* 0x0ECCEE rts */
    return 0;
}
