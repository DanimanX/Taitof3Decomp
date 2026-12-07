/* ROM 0x0BE9D2: (re)start the A4 panel object: clear its A4+0x0E block and the
 * A4+0x30..0x38 words, seed the timing/position fields from the level record
 * (0x0BF1C8), set the 0x258 dwell, point A4+0x72 at the A4+0x4E entry of the
 * 0x0BF40A table (and A4+0x52/A4+0x56 at the 0x0BEB5C one), run the big
 * A4 field reset 0x0BEA86 and copy the A5+0x4EB6 word into A4+0x106. */
#include "ea_auto.h"

/* cmp2.w: 1 when v is inside the SIGNED inclusive bounds {lo,hi}. */
static int c2_in(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr), hi = (int16_t)rd16(m, addr + 2u);

    return (int16_t)v >= lo && (int16_t)v <= hi;
}

/* 0x0C27E0: clear A4+0x0E..A4+0x4D and set A4+0x30/+0x34/+0x38 to -1. */
static void s_c27e0(const f3mem_t *m, uint32_t a4, uint32_t *a0p)
{
    uint32_t a0 = a4 + 0x000Eu;                          /* 0x0C27E0 lea.l */
    int i;

    for (i = 0; i < 8; i++) {                            /* 0x0C27E4..0x0C27F2 */
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    wr32(m, a4 + 0x0030u, 0xFFFFFFFFu);                  /* 0x0C27F4 */
    wr32(m, a4 + 0x0034u, 0xFFFFFFFFu);                  /* 0x0C27FC */
    wr32(m, a4 + 0x0038u, 0xFFFFFFFFu);                  /* 0x0C2804 */
    *a0p = a0;
}

/* 0x0BF164: A4+0x70 = 0x258. */
static void s_bf164(const f3mem_t *m, uint32_t a4)
{
    wr16(m, a4 + 0x0070u, 0x0258u);
}

/* 0x0BF1B6: A4+0x68 = A4+0x66, A4+0xA4 = A4+0x66 - 0x2E. */
static void s_bf1b6(const f3mem_t *m, uint32_t a4)
{
    uint16_t d0 = rd16(m, a4 + 0x0066u);                  /* 0x0BF1B6 */

    wr16(m, a4 + 0x0068u, d0);                           /* 0x0BF1BA */
    d0 = (uint16_t)(d0 - 0x002Eu);                       /* 0x0BF1BE */
    wr16(m, a4 + 0x00A4u, d0);                           /* 0x0BF1C2 */
}

/* 0x0C5778: clamp the word at A5-0x6104: -1..0 pass through, >0 becomes 9 and
 * anything smaller becomes 0. */
static uint16_t s_c5778(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 - 0x6104u);                 /* 0x0C5778 */

    if (c2_in(m, 0x000C5774u, d0))                       /* 0x0C577C bcc (bounds 0xC5774/0xC5776) */
        return d0;
    if ((int16_t)d0 > (int16_t)rd16(m, 0x000C5774u))     /* 0x0C5784 bgt */
        return rd16(m, 0x000C5776u);                     /* 0x0C5790 */
    return rd16(m, 0x000C5774u);                         /* 0x0C578A */
}

/* 0x0BF1C8: position A4+0xA0/A4+0xA4/A4+0x66 from the course record at
 * A5+0x1BBC; with no record it walks the 0x0C469A level table instead. */
static void s_bf1c8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint16_t d0, d1;
    uint32_t a0, a1;

    if ((int32_t)rd32(m, a5 + 0x1BBCu) > 0) {            /* 0x0BF1CC ble */
        a1 = rd32(m, a5 + 0x1BBCu);                      /* 0x0BF1D0 movea.l */
        /* 0x0BF1D4 move.w ([$44,a1],$10),d0 */
        d0 = rd16(m, rd32(m, a1 + 0x0044u) + 0x0010u);
        d1 = rd16(m, rd32(m, a1 + 0x0044u) + 0x0012u);   /* 0x0BF1DC */
        d0 = (uint16_t)(d0 + d1);                        /* 0x0BF1E4 */
        d0 = (uint16_t)((int16_t)d0 >> 1);               /* 0x0BF1E6 asr.w #1 */
        d0 = (uint16_t)(d0 + rd16(m, a1 + 0x000Cu));     /* 0x0BF1E8 */
        d0 = (uint16_t)(d0 - 0x0010u);                   /* 0x0BF1EC */
        wr16(m, a4 + 0x00A0u, d0);                       /* 0x0BF1F0 */
        d0 = rd16(m, rd32(m, a1 + 0x0044u) + 0x0014u);   /* 0x0BF1F4 */
        d0 = (uint16_t)(d0 + rd16(m, a1 + 0x0010u));     /* 0x0BF1FC */
        wr16(m, a4 + 0x0066u, d0);                       /* 0x0BF200 */
        d0 = (uint16_t)(d0 - 0x002Eu);                   /* 0x0BF204 */
        wr16(m, a4 + 0x00A4u, d0);                       /* 0x0BF208 */
        return;
    }
    push_long(m, r, 0x0BF214u);                          /* 0x0BF20E jsr 0x0C5778 */
    d0 = s_c5778(m, r);
    a0 = 0x000C469Au;                                    /* 0x0BF214 lea.l */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x0BF21A movea.l */
    {
        /* 0x0BF21E..0x0BF226 are long adds; 0x0BF22A swap d0 brings the HIGH word down */
        uint32_t sum = rd32(m, a5 + 0x1BACu) + rd32(m, a5 + 0x1BDCu) + rd32(m, a5 + 0x1BB0u);

        d0 = (uint16_t)(sum >> 16);
        r->d[0] = (sum << 16) | (sum >> 16);
    }
    /* 0x0BF22C suba.w #8,a0 ; 0x0BF230 cmp.w (a0),d0 ; 0x0BF232 blt */
    do {
        a0 -= 8u;
    } while ((int16_t)d0 < (int16_t)rd16(m, a0));
    a0 += 2u;                                            /* 0x0BF234 addq.w #2,a0 */
    wr16(m, a4 + 0x00A0u, rd16(m, a0));                  /* 0x0BF236 move.w (a0)+ */
    a0 += 2u;
    wr16(m, a4 + 0x00A4u, rd16(m, a0));                  /* 0x0BF23A */
    a0 += 2u;
    wr16(m, a4 + 0x0066u, rd16(m, a0));                  /* 0x0BF23E */
    a0 += 2u;
    r->a[0] = a0;
}

/* 0x0BEB2E: A4+0x72 = 0x0BF40A[A4+0x4E], A4+0x76 = *(A4+0x72 + 8). */
static void s_beb2e(const f3mem_t *m, uint32_t a4, uint32_t *a0p)
{
    uint16_t d0 = rd16(m, a4 + 0x004Eu);                 /* 0x0BEB2E */
    uint32_t a0 = rd32(m, 0x000BF40Au + (uint32_t)(int32_t)(int16_t)d0 * 4u);

    wr32(m, a4 + 0x0072u, a0);                           /* 0x0BEB3A move.l a0,$72(a4) */
    wr32(m, a4 + 0x0076u, rd32(m, a0 + 8u));             /* 0x0BEB3E */
    *a0p = a0;
}

/* 0x0BEB46: A4+0x52 = A4+0x56 = 0x0BEB5C[A4+0x4E]. */
static void s_beb46(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    uint16_t d0 = rd16(m, a4 + 0x004Eu);                 /* 0x0BEB46 */
    uint32_t v = rd32(m, 0x000BEB5Cu + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x0BEB4A */

    wr32(m, a4 + 0x0052u, v);                            /* 0x0BEB52 move.l d0,$52(a4) */
    wr32(m, a4 + 0x0056u, v);                            /* 0x0BEB56 */
    r->d[0] = v;
}

/* 0x0BEA86: reset the panel's motion/aim fields. */
static void s_bea86(const f3mem_t *m, uint32_t a4)
{
    wr16(m, a4 + 0x006Eu, 0u);                           /* 0x0BEA86 */
    wr16(m, a4 + 0x007Cu, 0u);                           /* 0x0BEA8A */
    wr16(m, a4 + 0x0084u, 0u);                           /* 0x0BEA8E */
    wr16(m, a4 + 0x0082u, 0xFFFFu);                      /* 0x0BEA92 */
    wr16(m, a4 + 0x0096u, 0xFFFFu);                      /* 0x0BEA98 */
    wr16(m, a4 + 0x0098u, 0x0002u);                      /* 0x0BEA9E */
    wr32(m, a4 + 0x009Cu, 0u);                           /* 0x0BEAA4 */
    wr32(m, a4 + 0x00AAu, 0u);                           /* 0x0BEAA8 */
    wr16(m, a4 + 0x0086u, 0x0001u);                      /* 0x0BEAAC */
    wr32(m, a4 + 0x00AEu, 0u);                           /* 0x0BEAB2 */
    wr16(m, a4 + 0x0830u, 0u);                           /* 0x0BEAB6 */
    wr16(m, a4 + 0x006Cu, 0u);                           /* 0x0BEABA */
    wr16(m, a4 + 0x084Au, 0u);                           /* 0x0BEABE */
    wr16(m, a4 + 0x0826u, 0u);                           /* 0x0BEAC2 */
    wr16(m, a4 + 0x0828u, 0u);                           /* 0x0BEAC6 */
    wr32(m, a4 + 0x005Au, 0u);                           /* 0x0BEACA */
    wr32(m, a4 + 0x0042u, 0u);                           /* 0x0BEACE */
    wr16(m, a4 + 0x0046u, 0u);                           /* 0x0BEAD2 */
    wr32(m, a4 + 0x003Eu, 0u);                           /* 0x0BEAD6 */
    wr16(m, a4 + 0x0832u, 0xFFFFu);                      /* 0x0BEADA */
    wr16(m, a4 + 0x00CEu, 0x8000u);                      /* 0x0BEAE0 */
    wr16(m, a4 + 0x00D0u, 0x7FFFu);                      /* 0x0BEAE6 */
    wr16(m, a4 + 0x082Au, 0x00B4u);                      /* 0x0BEAEC */
    wr32(m, a4 + 0x0062u, 0u);                           /* 0x0BEAF2 */
    wr32(m, a4 + 0x084Cu, 0xFFFFFFFFu);                  /* 0x0BEAF6 moveq #$ff,d0 */
    wr16(m, a4 + 0x0850u, 0xFFFFu);                      /* 0x0BEAFC move.w d0 */
    wr16(m, a4 + 0x0852u, 0xFFFFu);                      /* 0x0BEB00 */
    wr16(m, a4 + 0x0854u, 0xFFFFu);                      /* 0x0BEB04 */
    wr16(m, a4 + 0x0856u, 0xFFFFu);                      /* 0x0BEB08 */
}

static int ea_0be9d2_body(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];

    push_long(m, r, 0x0BE9D8u);                          /* 0x0BE9D2 jsr 0x0C27E0 */
    s_c27e0(m, a4, &r->a[0]);
    wr16(m, a4 + 0x0038u, 0x0001u);                      /* 0x0BE9D8 */
    push_long(m, r, 0x0BE9E2u);                          /* 0x0BE9DE bsr 0x0BF1C8 */
    s_bf1c8(m, r);
    push_long(m, r, 0x0BE9E6u);                          /* 0x0BE9E2 bsr 0x0BF164 */
    s_bf164(m, a4);
    push_long(m, r, 0x0BE9EAu);                          /* 0x0BE9E6 bsr 0x0BF1B6 */
    s_bf1b6(m, a4);
    push_long(m, r, 0x0BE9EEu);                          /* 0x0BE9EA bsr 0x0BEB2E */
    s_beb2e(m, a4, &r->a[0]);
    push_long(m, r, 0x0BE9F2u);                          /* 0x0BE9EE bsr 0x0BEA86 */
    s_bea86(m, a4);
    push_long(m, r, 0x0BE9F6u);                          /* 0x0BE9F2 bsr 0x0BEB46 */
    s_beb46(m, r, a4);
    wr16(m, a4 + 0x0106u, rd16(m, a5 + 0x4EB6u));        /* 0x0BE9F6 */
    wr16(m, a4 + 0x0858u, 0x0080u);                      /* 0x0BE9FC */
    r->a[7] += 4u;                                       /* 0x0BEA02 rts */
    return 0;
}

/* 0x0BE9D2 leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_0BE9D2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_0be9d2_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
