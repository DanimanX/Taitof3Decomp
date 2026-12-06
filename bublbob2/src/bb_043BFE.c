/* ROM 0x043BFE: allocate and spawn a special elemental bubble slot from stack args.
 * Fix: the movem.l d0-d2/d7/a0/a6,-(a7) frame was pushed twice (wrapper +
 * s_043BFE), so every argument read 24 bytes too low. */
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

/* ROM 0x043CD8: initialize a shot special bubble slot (A6, index D7) from shooter A0. */
static void h_043CD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a5 = r->a[5], a6 = r->a[6];
    int32_t d7_off = (int32_t)(int16_t)r->d[7] * 2;
    uint16_t d0w, quot, rem;
    uint32_t d1, d2;

    wr32(m, a6 + 0x30u, a0);                                             /* 0x043CD8 */
    wr8(m, a6 + 0x2Bu, 0u);                                              /* 0x043CDC */
    d0w = rd16(m, a0 + 0x6Eu);                                           /* 0x043CE2 */
    wr8(m, a6 + 0x0Eu, rd8(m, 0x042DFEu + (int32_t)(int16_t)d0w));       /* 0x043CE6 */
    wr32(m, a6 + 0x38u, rd32(m, 0x043D74u + (int32_t)(int16_t)d0w * 4)); /* 0x043CF0 */
    d0w = rd16(m, a0 + 0x7Au);                                           /* 0x043CFA */
    d1 = rd8(m, a5 + 0x25Eu + (int32_t)(int16_t)d0w);                    /* 0x043CFE-0x043D00 */
    d2 = rd8(m, a5 + 0x256u + (int32_t)(int16_t)d0w);                    /* 0x043D06-0x043D08 */
    d1 = rd16(m, 0x01A0ECu + (int32_t)(int16_t)d1 * 2);                  /* 0x043D0E */
    d2 = rd32(m, 0x01A0CCu + (int32_t)(int16_t)d2 * 4);                  /* 0x043D16 */
    r->d[0] = d2;                                                        /* 0x043D1E */
    d1 <<= 8;                                                            /* 0x043D20 */
    d2 >>= 8;                                                            /* 0x043D22 */
    quot = (uint16_t)(d1 / (uint16_t)d2);                                /* 0x043D24 */
    rem = (uint16_t)(d1 % (uint16_t)d2);
    d1 = ((uint32_t)rem << 16) | quot;
    r->d[1] = d1;
    r->d[2] = d2;
    wr8(m, a5 + 0x402u + (uint32_t)d7_off, (uint8_t)d1);                 /* 0x043D26 */
    wr8(m, a5 + 0x403u + (uint32_t)d7_off, (uint8_t)d1);                 /* 0x043D2C */
    wr8(m, a6 + 0x29u, 0xF3u);                                           /* 0x043D32 */
    r->a[7] += 4u;                                                       /* 0x043D38 */
}

/* ROM 0x043D3A: initialize a floating special bubble slot (A6, index D7) from caller stack args. */
static void h_043D3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    int32_t d7_off = (int32_t)(int16_t)r->d[7] * 2;
    uint16_t d0w;

    wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x40u);                           /* 0x043D3A */
    wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x20u);                           /* 0x043D40 */
    wr8(m, a6 + 0x2Bu, 1u);                                              /* 0x043D46 */
    d0w = (uint16_t)((rd16(m, sp + 0x36u) << 2) + rd16(m, sp + 0x32u));  /* 0x043D4C-0x043D52 */
    wr32(m, a6 + 0x38u, rd32(m, 0x043D84u + (int32_t)(int16_t)d0w * 4)); /* 0x043D56 */
    wr16(m, a5 + 0x402u + (uint32_t)d7_off, 0x0258u);                    /* 0x043D5C */
    d0w = rd16(m, sp + 0x34u);                                           /* 0x043D64 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    wr8(m, a6 + 0x29u, (uint8_t)d0w);                                    /* 0x043D68 */
    wr8(m, a6 + 0x0Eu, 0u);                                              /* 0x043D6C */
    r->a[7] += 4u;                                                       /* 0x043D72 */
}

static int s_043BFE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp_entry = r->a[7] + 24u, a5 = r->a[5];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2];
    uint32_t sv_d7 = r->d[7], sv_a0 = r->a[0], sv_a6 = r->a[6];
    uint32_t a0, a6;
    uint16_t d7;

    /* 0x043BFE movem.l d0-d2/d7/a0/a6,-(a7) is written by Bb_043BFE above; the
     * frame keeps a7 at sp_entry-24 (no second push). */
    a0 = rd32(m, r->a[7] + 0x2Au);                                       /* 0x043C02 */
    r->a[0] = a0;
    push_long(m, r, a5 - 0x66B8u);                                       /* 0x043C06 */
    push_word(m, r, 0x40u);                                              /* 0x043C0A */
    push_word(m, r, 0x17u);                                              /* 0x043C0E */
    push_long(m, r, 0u);                                                 /* 0x043C12 */
    push_long(m, r, 0x043C1Eu);                                          /* 0x043C18 */
    h_0174B2(m, r);
    a6 = rd32(m, r->a[7]);                                               /* 0x043C1E */
    r->a[6] = a6;
    d7 = rd16(m, r->a[7] + 4u);                                          /* 0x043C20 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    r->a[7] += 12u;                                                      /* 0x043C24 */
    if (a6 == 0u) {                                                      /* 0x043C28-0x043C2E */
        /* 0x043C30 (no capture reaches it yet, not counted) */
        if (a0 != 0u)
            wr8(m, a0 + 2u, rd8(m, a0 + 2u) | 0x20u);
    } else {
        int32_t d7_w = (int32_t)(int16_t)d7;
        uint16_t idx;
        wr16(m, a5 + 0x35Au, (uint16_t)(rd16(m, a5 + 0x35Au) + 1u));    /* 0x043C44 */
        wr8(m, a5 + 0x1FEu, (uint8_t)(rd8(m, a5 + 0x1FEu) + 1u));        /* 0x043C48 */
        wr32(m, a6, 0u);                                                 /* 0x043C4C */
        wr8(m, a6, 0x8Cu);                                               /* 0x043C52 */
        wr16(m, a5 + 0x3D2u + d7_w * 2, rd16(m, r->a[7] + 0x32u));        /* 0x043C56 */
        idx = ((uint16_t)r->d[0] == 0x4Cu) ? 0u : 0xFFFFu;               /* 0x043C5E-0x043C64 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | idx;
        push_long(m, r, 0x043C6Cu);                                      /* 0x043C66 */
        if (idx == 0u)
            h_043D3A(m, r);
        else
            h_043CD8(m, r);
        wr16(m, a6 + 4u, 0u);                                            /* 0x043C6C */
        wr16(m, a6 + 0x10u, 0u);                                         /* 0x043C72 */
        push_long(m, r, 0x043C7Cu);                                      /* 0x043C78 */
        if (Bb_044D7C(m, r) < 0)
            return -1;
        wr16(m, a6 + 0x18u, 0x1212u);                                    /* 0x043C7C */
        wr16(m, a6 + 0x16u, 4u);                                         /* 0x043C82 */
        wr16(m, a6 + 0x3Eu, 0xFFFFu);                                    /* 0x043C88 */
        wr16(m, a6 + 0x3Cu, 0u);                                         /* 0x043C8E */
        wr32(m, a6 + 0x34u, rd32(m, r->a[7] + 0x26u));                   /* 0x043C94 */
        wr8(m, a6 + 0x14u, rd8(m, r->a[7] + 0x1Du));                     /* 0x043C9A */
        push_long(m, r, a6);                                             /* 0x043CA0 */
        push_long(m, r, 0x043CA6u);                                      /* 0x043CA2 */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                                   /* 0x043CA6 */
        if (a0 != 0u) {                                                  /* 0x043CAA-0x043CB0 */
            uint32_t d0 = r->d[0];
            if (rd8(m, a0) & 2u)                                         /* 0x043CB2-0x043CB6 */
                d0 = (uint32_t)-(int32_t)d0;                             /* 0x043CB8 */
            r->d[0] = d0;
            wr32(m, a6 + 0x2Cu, d0);                                     /* 0x043CBA */
        }
        wr32(m, a6 + 6u, rd32(m, r->a[7] + 0x22u));                      /* 0x043CBE */
        wr32(m, a6 + 0x0Au, rd32(m, r->a[7] + 0x1Eu));                   /* 0x043CC4 */
    }
    r->d[0] = sv_d0; r->d[1] = sv_d1; r->d[2] = sv_d2;                   /* 0x043CCA */
    r->d[7] = sv_d7; r->a[0] = sv_a0; r->a[6] = sv_a6;
    r->a[7] = sp_entry + 4u;                                             /* 0x043CCE rts */
    return 0;
}

/* prologue/epilogue restore: the ROM saves d0-d2/d7/a0/a6 at entry (movem.l d0-d2/d7/a0/a6,-(a7))
 * and pops it before the rts; the body is s_043BFE (unchanged translation). */
int Bb_043BFE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    int rc;

    r->a[7] = sp0 - 0x18u;                    /* movem.l d0-d2/d7/a0/a6,-(a7) */
    wr32(m, r->a[7] + 0x00u, r->d[0]);
    wr32(m, r->a[7] + 0x04u, r->d[1]);
    wr32(m, r->a[7] + 0x08u, r->d[2]);
    wr32(m, r->a[7] + 0x0Cu, r->d[7]);
    wr32(m, r->a[7] + 0x10u, r->a[0]);
    wr32(m, r->a[7] + 0x14u, r->a[6]);
    rc = s_043BFE(m, r);
    r->a[7] = sp0 + 4u;                     /* movem.l (a7)+ ; rts */
    return rc;
}
