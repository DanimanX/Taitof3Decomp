/* ROM 0x042B4E: allocate and initialize a player or special bubble slot from stack args.
 * Round 2: s_042B4E no longer decrements A7 again (the prologue frame is it). */
#include "bb_auto.h"

/* ROM 0x0174B2: find a free slot: the first of count+1 records with bit 7 of byte 0 clear. */
static void h_0174B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 0x0Cu);                                   /* 0x0174B6 */
    uint16_t d0 = rd16(m, sp + 8u), d1 = rd16(m, sp + 0x0Au);            /* 0x0174BA-0x0174BE */
    uint32_t d2 = 0u;                                                    /* 0x0174C2 moveq #0,d2 */

    wr32(m, sp - 16u, r->d[0]);                                          /* 0x0174B2 movem.l d0-d2/a0,-(a7) */
    wr32(m, sp - 12u, r->d[1]);
    wr32(m, sp - 8u, r->d[2]);
    wr32(m, sp - 4u, r->a[0]);
    for (;;) {
        if (!(rd8(m, a0) & 0x80u)) {                                     /* 0x0174C4 btst #7,(a0) */
            wr8(m, a0, 0u);                                              /* 0x0174CA-0x0174E0 */
            wr8(m, a0 + 1u, 0u);
            wr8(m, a0 + 2u, 0u);
            wr8(m, a0 + 3u, 0u);
            wr8(m, a0 + 0x0Fu, 0u);
            wr32(m, sp + 4u, a0);                                        /* 0x0174E6 */
            wr16(m, sp + 8u, (uint16_t)d2);                              /* 0x0174EA */
            break;
        }
        a0 += (uint32_t)(int32_t)(int16_t)d1;                            /* 0x0174F0 adda.w d1,a0 */
        d2 += 1u;                                                        /* 0x0174F2 */
        d0 = (uint16_t)(d0 - 1u);                                        /* 0x0174F4 dbra */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                                                       /* 0x0174F8 movem.l (a7)+ ; 0x0174FC rts */
}

/* 0x042DB6 (no capture reaches it yet, not counted) */
static void h_042DB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    int32_t d7_off = (int32_t)(int16_t)r->d[7] * 2;
    uint16_t d0w;
    uint32_t idx;

    wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x40u);
    wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x20u);
    wr32(m, a6 + 0x38u, 0x044DF6u);
    wr8(m, a6 + 0x2Bu, 1u);
    d0w = rd16(m, sp + 0x42u);
    wr8(m, a6 + 0x0Eu, rd8(m, 0x042DFEu + (int32_t)(int16_t)d0w));
    wr16(m, a5 + 0x402u + (uint32_t)d7_off, rd16(m, a5 + 0x1CCu));
    d0w = rd16(m, sp + 0x44u);
    wr8(m, a6 + 0x29u, (uint8_t)d0w);
    idx = (rd32(m, a5 + 0x36Cu) >> 16) & 3u;
    wr16(m, a5 + 0x36Cu, (uint16_t)(rd16(m, a5 + 0x36Cu) + 1u));
    wr32(m, a5 + 0x35Cu + idx * 4u, a6);
    r->d[0] = idx;
    r->d[2] = 0u;
    r->a[7] += 4u;
}

/* ROM 0x042C46: initialize a player-shot bubble slot (A6, index D7) from shooter A0. */
static void h_042C46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a5 = r->a[5], a6 = r->a[6];
    int32_t d7_off = (int32_t)(int16_t)r->d[7] * 2;
    uint16_t d0w, d1w, quot, rem;
    uint32_t d1, d2;

    wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x40u);                           /* 0x042C46 */
    wr32(m, a6 + 0x38u, 0x044DC4u);                                      /* 0x042C4C */
    wr32(m, a6 + 0x30u, a0);                                             /* 0x042C54 */
    wr8(m, a6 + 0x2Bu, 0u);                                              /* 0x042C58 */
    d0w = rd16(m, a0 + 0x6Eu);                                           /* 0x042C5E */
    wr8(m, a6 + 0x0Eu, rd8(m, 0x042DFEu + (int32_t)(int16_t)d0w));       /* 0x042C62 */
    d0w = rd16(m, a0 + 0x7Au);                                           /* 0x042C6C */
    d1 = rd8(m, a5 + 0x25Eu + (int32_t)(int16_t)d0w);                    /* 0x042C70-0x042C72 */
    d2 = rd8(m, a5 + 0x256u + (int32_t)(int16_t)d0w);                    /* 0x042C78-0x042C7A */
    d1 = rd16(m, 0x01A0ECu + (int32_t)(int16_t)d1 * 2);                  /* 0x042C80 */
    d2 = rd32(m, 0x01A0CCu + (int32_t)(int16_t)d2 * 4);                  /* 0x042C88 */
    r->d[0] = d2;                                                        /* 0x042C90 */
    d1 <<= 8;                                                            /* 0x042C92 */
    d2 >>= 8;                                                            /* 0x042C94 */
    quot = (uint16_t)(d1 / (uint16_t)d2);                                /* 0x042C96 */
    rem = (uint16_t)(d1 % (uint16_t)d2);
    d1 = ((uint32_t)rem << 16) | quot;
    wr8(m, a5 + 0x402u + (uint32_t)d7_off, (uint8_t)d1);                 /* 0x042C98 */
    wr8(m, a5 + 0x403u + (uint32_t)d7_off, (uint8_t)d1);                 /* 0x042C9E */
    wr8(m, a6 + 0x29u, 0xF3u);                                           /* 0x042CA4 */
    d1 = rd8(m, a6 + 0x14u);                                             /* 0x042CAA-0x042CAC */
    if ((uint8_t)d1 != 3u) {                                             /* 0x042CB0-0x042CB4 */
        /* 0x042CB6 (no capture reaches it yet, not counted) */
        d1w = (uint16_t)(((uint16_t)d1 << 2) + rd16(m, a0 + 0x6Eu));
        d1 = (d1 & 0xFFFF0000u) | d1w;
        r->d[0] = rd32(m, 0x04231Eu + (int32_t)(int16_t)d1w * 8);
        d2 = rd32(m, 0x042322u + (int32_t)(int16_t)d1w * 8);
        wr8(m, a5 + 0x402u + (uint32_t)d7_off, rd8(m, 0x042C66u + (int32_t)(int16_t)d1w));
        wr8(m, a5 + 0x403u + (uint32_t)d7_off, rd8(m, a5 + 0x402u + (uint32_t)d7_off));
    }
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] += 4u;                                                       /* 0x042CDC */
}

static int s_042B4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp_entry = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2], sv_d3 = r->d[3];
    uint32_t sv_d4 = r->d[4], sv_d5 = r->d[5], sv_d6 = r->d[6], sv_d7 = r->d[7];
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6];
    uint32_t a0, a6;
    uint16_t d7;

    /* 0x042B4E movem.l d0-d7/a0/a6,-(a7): the 40-byte frame is written by
     * Bb_042B4E's prologue, which already left A7 at SP-0x28 here. */
    a0 = rd32(m, r->a[7] + 0x3Au);                                       /* 0x042B52 */
    r->a[0] = a0;
    push_long(m, r, a5 - 0x66B8u);                                       /* 0x042B56 */
    push_word(m, r, 0x40u);                                              /* 0x042B5A */
    push_word(m, r, 0x17u);                                              /* 0x042B5E */
    push_long(m, r, 0u);                                                 /* 0x042B62 */
    push_long(m, r, 0x042B6Eu);                                          /* 0x042B68 */
    h_0174B2(m, r);
    a6 = rd32(m, r->a[7]);                                               /* 0x042B6E */
    r->a[6] = a6;
    d7 = rd16(m, r->a[7] + 4u);                                          /* 0x042B70 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    r->a[7] += 12u;                                                      /* 0x042B74 */
    if (a6 == 0u) {                                                      /* 0x042B78-0x042B7E */
        /* 0x042B80 (no capture reaches it yet, not counted) */
        if (a0 != 0u)
            wr8(m, a0 + 2u, rd8(m, a0 + 2u) | 0x20u);
    } else {
        int32_t d7_w = (int32_t)(int16_t)d7;
        wr16(m, a5 + 0x35Au, (uint16_t)(rd16(m, a5 + 0x35Au) + 1u));    /* 0x042B94 */
        wr32(m, a6, 0u);                                                 /* 0x042B98 */
        wr8(m, a6, 0x8Cu);                                               /* 0x042B9E */
        wr8(m, a6 + 0x14u, rd8(m, r->a[7] + 0x2Du));                     /* 0x042BA2 */
        if ((uint16_t)r->d[0] == 0x22u) {                                /* 0x042BA8-0x042BAC */
            /* 0x042BAE (no capture reaches it yet, not counted) */
            push_long(m, r, 0x042BB2u);
            h_042DB6(m, r);
        } else {
            push_long(m, r, 0x042BB8u);                                  /* 0x042BB4 */
            h_042C46(m, r);
        }
        wr8(m, a5 + 0x432u + d7_w, 0u);                                  /* 0x042BB8 */
        wr8(m, a5 + 0x44Au + d7_w, 0u);                                  /* 0x042BC0 */
        wr8(m, a6 + 0x29u, 3u);                                          /* 0x042BC8 */
        wr32(m, a6 + 0x22u, 0u);                                         /* 0x042BCE */
        wr16(m, a6 + 4u, 0u);                                            /* 0x042BD6 */
        wr16(m, a6 + 0x10u, 0u);                                         /* 0x042BDC */
        push_long(m, r, 0x042BE6u);                                      /* 0x042BE2 */
        if (Bb_044D7C(m, r) < 0)
            return -1;
        wr16(m, a6 + 0x18u, 0x1212u);                                    /* 0x042BE6 */
        wr16(m, a6 + 0x16u, 4u);                                         /* 0x042BEC */
        wr16(m, a6 + 0x3Eu, 0xFFFFu);                                    /* 0x042BF2 */
        wr16(m, a6 + 0x3Cu, 0u);                                         /* 0x042BF8 */
        wr32(m, a6 + 0x34u, rd32(m, r->a[7] + 0x36u));                   /* 0x042BFE */
        push_long(m, r, a6);                                             /* 0x042C04 */
        push_long(m, r, 0x042C0Au);                                      /* 0x042C06 */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                                   /* 0x042C0A */
        if (a0 != 0u) {                                                  /* 0x042C0E-0x042C14 */
            uint32_t d0 = r->d[0];
            if (rd8(m, a0) & 2u)                                         /* 0x042C16-0x042C1A */
                d0 = (uint32_t)-(int32_t)d0;                             /* 0x042C1C */
            r->d[0] = d0;
            wr32(m, a6 + 0x2Cu, d0);                                     /* 0x042C1E */
            wr32(m, a5 + 0x372u + d7_w * 4, r->d[2]);                    /* 0x042C22 */
        }
        wr32(m, a6 + 6u, rd32(m, r->a[7] + 0x32u));                      /* 0x042C28 */
        wr32(m, a6 + 0x0Au, rd32(m, r->a[7] + 0x2Eu));                   /* 0x042C2E */
        wr32(m, a6 + 0x1Au, rd32(m, a6 + 6u));                           /* 0x042C34 */
        wr32(m, a6 + 0x1Eu, rd32(m, a6 + 0x0Au));                        /* 0x042C3A */
    }
    r->d[0] = sv_d0; r->d[1] = sv_d1; r->d[2] = sv_d2; r->d[3] = sv_d3;  /* 0x042C40 */
    r->d[4] = sv_d4; r->d[5] = sv_d5; r->d[6] = sv_d6; r->d[7] = sv_d7;
    r->a[0] = sv_a0; r->a[6] = sv_a6;
    r->a[7] = sp_entry + 4u;                                             /* 0x042C44 rts */
    return 0;
}

/* prologue/epilogue restore: the ROM saves d0-d7/a0/a6 at entry (movem.l d0-d7/a0/a6,-(a7))
 * and pops it before the rts; the body is s_042B4E (unchanged translation). */
int Bb_042B4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    int rc;

    r->a[7] = sp0 - 0x28u;                    /* movem.l d0-d7/a0/a6,-(a7) */
    wr32(m, r->a[7] + 0x00u, r->d[0]);
    wr32(m, r->a[7] + 0x04u, r->d[1]);
    wr32(m, r->a[7] + 0x08u, r->d[2]);
    wr32(m, r->a[7] + 0x0Cu, r->d[3]);
    wr32(m, r->a[7] + 0x10u, r->d[4]);
    wr32(m, r->a[7] + 0x14u, r->d[5]);
    wr32(m, r->a[7] + 0x18u, r->d[6]);
    wr32(m, r->a[7] + 0x1Cu, r->d[7]);
    wr32(m, r->a[7] + 0x20u, r->a[0]);
    wr32(m, r->a[7] + 0x24u, r->a[6]);
    rc = s_042B4E(m, r);
    r->a[7] = sp0 + 4u;                     /* movem.l (a7)+ ; rts */
    return rc;
}
