/* ROM 0x14426A: open the ending scene. It stores D1 into the count D0 of the
 * caller's list, pokes the three background-row palette strips
 * (0x62B230/0x62B430/0x62B630 or their flipped 0x62B3D0/0x62B5D0/0x62B7D0
 * twins when A5-0x7EC2 is set) with 0x7004 / 0x7008 / 0x700C, seeds
 * A4+4 = 0xFF77 and A5+0x1C0C = 0xFF70, decompresses the 0x145B18 plane into
 * 0x611700 through 0x006814, starts the A5+0x3612 fade-in with
 * (0x66, 0x1E, 0x10, 0x7F, 0x7F) through 0x132BDA and hands the ending text
 * to 0x1456BE. */
#include "ea_auto.h"

/* Set when a callee reached from a helper could not finish: the entry then reports the bail. */
static int ea_callee_bailed;

/* 0x1456BE: draw the two ending lines 0x145AF0 / 0x145AFE, unless the
 * A5+0x34FE gate is set. */
static int s_1456be(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t e = r->a[7];

    if (rd16(m, r->a[5] + 0x34FEu) != 0u) {          /* 0x1456BE tst.w/beq */
        r->a[7] = e + 4u;                            /* 0x1456C6 rts */
        return 0;
    }

    /* 0x1456C8..0x1456F0: first line */
    push_word(m, r, 0x0001u);
    push_word(m, r, 0x0000u);
    push_word(m, r, 0x0080u);
    push_word(m, r, 0x0000u);
    push_word(m, r, 0x001Cu);
    push_word(m, r, 0x0040u);
    push_word(m, r, 0x00A0u);
    push_long(m, r, 0x00145AF0u);
    push_long(m, r, 0x001456F0u);
    if (Ea_12C348(m, r) != 0) ea_callee_bailed = 1;                           /* 0x1456EA jsr $12c348 */
    r->a[7] += 18u;                                  /* 0x1456F0 lea.l $12(a7),a7 */

    /* 0x1456F4..0x14571C: second line */
    push_word(m, r, 0x0001u);
    push_word(m, r, 0x0000u);
    push_word(m, r, 0x0000u);
    push_word(m, r, 0x0000u);
    push_word(m, r, 0x001Cu);
    push_word(m, r, 0x0060u);
    push_word(m, r, 0x00A0u);
    push_long(m, r, 0x00145AFEu);
    push_long(m, r, 0x0014571Cu);
    if (Ea_12C348(m, r) != 0) ea_callee_bailed = 1;                           /* 0x145716 jsr $12c348 */
    r->a[7] += 18u;                                  /* 0x14571C */

    r->a[7] = e + 4u;                                /* 0x145720 rts */
    return 0;
}

/* 0x132BDA: start the fade-in for the 0x66..0x3612 block. Args at (8,A6)..
 * (0x10,A6): d0 = rate, d1 = steps, d2 = first, d3 = last, d4 = span. It also
 * queues the sound group through 0x00342E and derives the A5+0x361E step from
 * (d3 - d2) / d1. */
static void s_132bda(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t e = r->a[7];
    uint32_t a6, d0, d1, d2, d3, d4;

    r->a[7] = e - 4u;                                /* 0x132BDA link.w a6,#0 */
    wr32(m, r->a[7], r->a[6]);
    a6 = r->a[7];

    r->a[7] = a6 - 52u;                              /* 0x132BDE movem.l d0-d7/a0-a4 */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->d[6]);
    wr32(m, r->a[7] + 28u, r->d[7]);
    wr32(m, r->a[7] + 32u, r->a[0]);
    wr32(m, r->a[7] + 36u, r->a[1]);
    wr32(m, r->a[7] + 40u, r->a[2]);
    wr32(m, r->a[7] + 44u, r->a[3]);
    wr32(m, r->a[7] + 48u, r->a[4]);

    if (rd16(m, r->a[5] + 0x3612u) == 0u) {          /* 0x132BE2 tst.w/bne */
        d0 = set_word(r->d[0], rd16(m, a6 + 0x0008u)); /* 0x132BEA */
        d1 = set_word(r->d[1], rd16(m, a6 + 0x000Au)); /* 0x132BEE */
        d2 = set_word(r->d[2], rd16(m, a6 + 0x000Cu)); /* 0x132BF2 */
        d3 = set_word(r->d[3], rd16(m, a6 + 0x000Eu)); /* 0x132BF6 */
        d4 = set_word(r->d[4], rd16(m, a6 + 0x0010u)); /* 0x132BFA */
        wr16(m, r->a[5] + 0x3612u, (uint16_t)d0);    /* 0x132BFE */
        wr16(m, r->a[5] + 0x3614u, (uint16_t)d0);    /* 0x132C02 */

        /* 0x132C06 movem.l d1-d4,-(a7) ; 0x132C0A.. push d2, d0 */
        r->a[7] = a6 - 52u - 16u;
        wr32(m, r->a[7] + 0u, d1);
        wr32(m, r->a[7] + 4u, d2);
        wr32(m, r->a[7] + 8u, d3);
        wr32(m, r->a[7] + 12u, d4);
        push_word(m, r, (uint16_t)d2);
        push_word(m, r, (uint16_t)d0);
        push_long(m, r, 0x00132C14u);
        Ea_00342E(m, r);                             /* 0x132C0E jsr $342e */
        r->a[7] += 4u;                               /* 0x132C14 addq.l #$4,a7 */
        d1 = rd32(m, r->a[7] + 0u);                  /* 0x132C16 movem.l (a7)+ */
        d2 = rd32(m, r->a[7] + 4u);
        d3 = rd32(m, r->a[7] + 8u);
        d4 = rd32(m, r->a[7] + 12u);
        r->a[7] += 16u;

        wr16(m, r->a[5] + 0x3616u, (uint16_t)d1);    /* 0x132C1A */
        if ((uint16_t)d1 == 0u)                       /* 0x132C1E bne */
            d1 = 1u;                                  /* 0x132C22 moveq #$1,d1 */
        wr16(m, r->a[5] + 0x361Au, (uint16_t)d2);    /* 0x132C24 */
        wr16(m, r->a[5] + 0x3618u, (uint16_t)d3);    /* 0x132C28 */
        wr16(m, r->a[5] + 0x3622u, (uint16_t)d4);    /* 0x132C2C */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 - (uint16_t)d2)); /* 0x132C30 */
        d3 = (d3 << 16) | (d3 >> 16);                /* 0x132C32 swap d3 */
        d3 = set_word(d3, 0u);                        /* 0x132C34 clr.w d3 */
        d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)d1; /* 0x132C36 ext.l d1 */
        /* 0x132C38 divs.l d1,d3: the 32/32 form leaves the whole 32-bit
         * quotient in D3 (the captured step word is 0x0003B333 for
         * 0x6F0000 / 0x1E, not a packed remainder|quotient). */
        if ((int32_t)d1 != 0)
            d3 = (uint32_t)((int32_t)d3 / (int32_t)d1);
        wr32(m, r->a[5] + 0x361Eu, d3);              /* 0x132C3C */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                 /* 0x132C40 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->d[6] = rd32(m, r->a[7] + 24u);
    r->d[7] = rd32(m, r->a[7] + 28u);
    r->a[0] = rd32(m, r->a[7] + 32u);
    r->a[1] = rd32(m, r->a[7] + 36u);
    r->a[2] = rd32(m, r->a[7] + 40u);
    r->a[3] = rd32(m, r->a[7] + 44u);
    r->a[4] = rd32(m, r->a[7] + 48u);
    r->a[6] = rd32(m, a6 + 0u);                      /* 0x132C44 unlk a6 */
    r->a[7] = a6 + 4u;                               /* 0x132C46 rts */
}

int Ea_14426A(const f3mem_t *m, f3regs_t *r)
{
    ea_callee_bailed = 0;
    const uint32_t sp = r->a[7];
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    /* 0x14426A move.w d1,(a0)+ ; 0x14426C dbra d0 */
    for (;;) {
        wr16(m, a0, (uint16_t)d1);
        a0 += 2u;
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u);
        if ((uint16_t)d0 == 0xFFFFu) break;
    }

    /* 0x144288..0x1442B8: 0x62B230 / 0x62B3D0 strip */
    if (rd16(m, a5 - 0x7EC2u) == 0u) {
        a0 = 0x0062B230u;                            /* 0x144290 */
        d0 = set_word(d0, 0u);                       /* 0x144296 */
        d1 = set_word(d1, 0x7004u);                  /* 0x14429A */
        wr16(m, a0, (uint16_t)d1);                   /* 0x14429E move.w d1,(a0)+ */
        a0 += 2u;
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u);
    } else {
        a0 = 0x0062B3D0u;                            /* 0x1442A8 */
        d0 = set_word(d0, 0u);
        d1 = set_word(d1, 0x7004u);
        a0 -= 2u;
        wr16(m, a0, (uint16_t)d1);                   /* 0x1442B6 move.w d1,-(a0) */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u);
    }

    /* 0x1442BC..0x1442EC: 0x62B430 / 0x62B5D0 strip */
    if (rd16(m, a5 - 0x7EC2u) == 0u) {
        a0 = 0x0062B430u;                            /* 0x1442C4 */
        d0 = set_word(d0, 0u);
        d1 = set_word(d1, 0x7008u);                  /* 0x1442CE */
        wr16(m, a0, (uint16_t)d1);
        a0 += 2u;
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u);
    } else {
        a0 = 0x0062B5D0u;                            /* 0x1442DC */
        d0 = set_word(d0, 0u);
        d1 = set_word(d1, 0x7008u);
        a0 -= 2u;
        wr16(m, a0, (uint16_t)d1);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u);
    }

    /* 0x1442F0..0x144320: 0x62B630 / 0x62B7D0 strip */
    if (rd16(m, a5 - 0x7EC2u) == 0u) {
        a0 = 0x0062B630u;                            /* 0x1442F8 */
        d0 = set_word(d0, 0u);
        d1 = set_word(d1, 0x700Cu);                  /* 0x144302 */
        wr16(m, a0, (uint16_t)d1);
        a0 += 2u;
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u);
    } else {
        a0 = 0x0062B7D0u;                            /* 0x144310 */
        d0 = set_word(d0, 0u);
        d1 = set_word(d1, 0x700Cu);
        a0 -= 2u;
        wr16(m, a0, (uint16_t)d1);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u);
    }

    wr16(m, a4 + 0x0004u, 0xFF77u);                  /* 0x144324 */
    wr16(m, a5 + 0x1C0Cu, 0xFF70u);                  /* 0x14432A */

    /* 0x144330..0x14434A: decompress 0x145B18 into 0x611700 */
    push_word(m, r, 0x0000u);
    push_word(m, r, 0x00E8u);
    push_long(m, r, 0x00611700u);
    push_long(m, r, 0x00145B18u);
    push_long(m, r, 0x0014434Au);
    Ea_006814(m, r);                                 /* 0x144344 jsr $6814 */
    r->a[7] += 12u;                                  /* 0x14434A lea.l $c(a7),a7 */

    /* 0x14434E..0x144368: fade-in parameters */
    push_word(m, r, 0x007Fu);
    push_word(m, r, 0x007Fu);
    push_word(m, r, 0x0010u);
    push_word(m, r, 0x001Eu);
    push_word(m, r, 0x0066u);
    push_long(m, r, 0x00144368u);
    s_132bda(m, r);                                  /* 0x144362 jsr $132bda */
    r->a[7] += 10u;                                  /* 0x144368 lea.l $a(a7),a7 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;

    (void)s_1456be(m, r);                            /* 0x14436C bsr.w $1456be */

    r->a[7] = sp + 4u;                               /* 0x144370 rts */
    return ea_callee_bailed ? -1 : 0;
}
