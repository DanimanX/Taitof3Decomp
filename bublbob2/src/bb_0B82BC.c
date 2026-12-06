/* ROM 0x0B82BC: spawn a radial fan of effects from caller A0 (stack SP+0x12)
 * at position (x SP+0xA, y SP+6) with +0x14 = byte SP+5 and +0x34 = SP+0xE,
 * stepping angle by 0x0B83D8[A5+0x6D3C & 0x1F] up to 0x80 via 0x0B035C and
 * 0x0BDD3E, animating each via 0x0431AE, then playing sound 0x53 via 0x0F42E6
 * unless muted.
 * Fix (stack): 0x0174FE writes its own movem now; the entry movem mask was
 * passed in ROM (reversed) bit order to push_movem - corrected 0xDB90 -> 0x09DB.
 * Round 3: d0 = $6d3c(a5) & 0x1f was never written back, so 0x0F42E6 saved
 * the stale d0 (3) in its frame. */
#include "bb_auto.h"

/* ROM 0x0B035C: allocate and initialize an effect slot from A5-0x60B8 via
 * 0x0174FE; carry set if none free. */
static int h_0B035C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3;

    push_long(m, r, r->a[5] - 0x60B8u);                    /* 0x0B035C */
    push_word(m, r, 0x40u);                                /* 0x0B0360 */
    push_word(m, r, 0x2Bu);                                /* 0x0B0364 */
    push_long(m, r, 0u);                                   /* 0x0B0368 */
    push_long(m, r, 0x000B0374u);                          /* 0x0B036E jsr 0x0174FE */
    /* 0x0174FE movem.l d0-d2/a0,-(a7): Bb_0174FE writes its own frame now. */
    if (Bb_0174FE(m, r) < 0)
        return -1;
    a3 = rd32(m, r->a[7]);                                 /* 0x0B0374 */
    r->a[3] = a3;
    r->a[7] += 0x0Cu;                                      /* 0x0B0376 */
    if (a3 == 0u) {                                        /* 0x0B037A-0x0B0380 */
        r->sr |= 1u;                                       /* 0x0B0382 */
        r->a[7] += 4u;                                     /* 0x0B0386 rts */
        return 0;
    }
    wr32(m, a3, 0u);                                       /* 0x0B0388 */
    wr8(m, a3, 0x8Cu);                                     /* 0x0B038A */
    wr16(m, a3 + 4u, 0u);                                  /* 0x0B038E */
    wr32(m, a3 + 6u, 0u);                                  /* 0x0B0392 */
    wr32(m, a3 + 0x0Au, 0u);                               /* 0x0B0396 */
    wr8(m, a3 + 0x0Eu, 0u);                                /* 0x0B039A */
    wr16(m, a3 + 0x10u, 0u);                               /* 0x0B039E */
    wr16(m, a3 + 0x12u, 0xFE00u);                          /* 0x0B03A2 */
    wr8(m, a3 + 0x26u, 0u);                                /* 0x0B03A8 */
    r->sr &= ~1u;                                          /* 0x0B03AC */
    r->a[7] += 4u;                                         /* 0x0B03B0 rts */
    return 0;
}

int Bb_0B82BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t sv0 = r->d[0], sv1 = r->d[1], sv3 = r->d[3], sv4 = r->d[4];
    uint32_t sv6 = r->d[6], sv7 = r->d[7], sva0 = r->a[0], sva3 = r->a[3];
    uint32_t a0 = rd32(m, sp + 0x12u);                     /* 0x0B82C0 ($32 - $20) */
    uint32_t arg_34 = rd32(m, sp + 0x0Eu);                 /* 0x0B82F8 ($2e - $20) */
    uint32_t arg_x = rd32(m, sp + 0x0Au);                  /* 0x0B831C ($2a - $20) */
    uint32_t arg_y = rd32(m, sp + 6u);                     /* 0x0B8322 ($26 - $20) */
    uint8_t arg_14 = rd8(m, sp + 5u);                      /* 0x0B8310 ($25 - $20) */
    uint16_t idx = rd16(m, a5 + 0x6D3Cu) & 0x1Fu;          /* 0x0B82C4-0x0B82C8 */
    uint16_t d7 = rd16(m, 0x000B83D8u + (uint32_t)idx * 2u); /* 0x0B82CC */
    uint16_t d1 = 0u, d6 = 1u;                             /* 0x0B82D2-0x0B82D4 */

    push_movem(m, r, 0x09DBu);             /* 0x0B82BC movem.l d0-d1/d3-d4/d6-d7/a0/a3,-(a7) (mask 0xDB90 reversed) */
    r->d[0] = set_word(r->d[0], idx);      /* 0x0B82C4-0x0B82C8 move.w $6d3c(a5),d0 ; andi.w #$1f,d0 */
    r->a[0] = a0;
    r->d[1] = set_word(r->d[1], d1);
    r->d[6] = set_word(r->d[6], d6);
    r->d[7] = set_word(r->d[7], d7);
    for (;;) {
        uint32_t a3, cfc, d3, d4;

        push_long(m, r, 0x000B82DEu);                      /* 0x0B82D8 jsr 0x0B035C */
        if (h_0B035C(m, r) < 0)
            return -1;
        a3 = r->a[3];
        if (r->sr & 1u)                                    /* 0x0B82DE bcs 0x0B83D2 */
            goto out;
        wr8(m, a3 + 2u, (uint8_t)(rd8(m, a3 + 2u) | 0x40u)); /* 0x0B82E2 */
        wr16(m, a3 + 4u, 0x0C32u);                         /* 0x0B82E8 */
        wr16(m, a3 + 0x18u, 0x1111u);                      /* 0x0B82EE */
        wr16(m, a3 + 0x16u, 0u);                           /* 0x0B82F4 */
        wr32(m, a3 + 0x34u, arg_34);                       /* 0x0B82F8 */
        cfc = rd32(m, a5 + 0x6CFCu);                       /* 0x0B82FE */
        if (cfc == 0xFFFFFFFFu)                            /* 0x0B8306 beq 0x0B83D2 */
            goto out;
        wr32(m, a3 + 0x30u, cfc);                          /* 0x0B830A */
        wr8(m, a3 + 0x14u, arg_14);                        /* 0x0B8310 */
        wr8(m, a3 + 0x22u, 7u);                            /* 0x0B8316 */
        wr32(m, a3 + 6u, arg_x);                           /* 0x0B831C */
        wr32(m, a3 + 0x0Au, arg_y);                        /* 0x0B8322 */
        wr8(m, a3 + 0x27u, 9u);                            /* 0x0B8328 */
        wr8(m, a3 + 0x26u, (uint8_t)d6);                   /* 0x0B832E */
        push_word(m, r, d1);                               /* 0x0B8332 */
        push_word(m, r, 0x0200u);                          /* 0x0B8334 */
        push_long(m, r, 0u);                               /* 0x0B8338 */
        push_long(m, r, 0u);                               /* 0x0B833E */
        push_long(m, r, 0x000B834Au);                      /* 0x0B8344 jsr 0x0BDD3E */
        if (Bb_0BDD3E(m, r) < 0)
            return -1;
        d3 = rd32(m, r->a[7] + 4u);                        /* 0x0B834A */
        d4 = rd32(m, r->a[7]);                             /* 0x0B834E */
        r->a[7] += 0x0Cu;                                  /* 0x0B8350 */
        if (rd8(m, a0 + 3u) & 1u)                          /* 0x0B8354-0x0B835A */
            d3 = (uint32_t)(-(int32_t)d3);                 /* 0x0B835C */
        wr32(m, a3 + 6u, rd32(m, a3 + 6u) + d3);           /* 0x0B835E */
        wr32(m, a3 + 0x0Au, rd32(m, a3 + 0x0Au) + d4);     /* 0x0B8362 */
        d3 = (uint32_t)((int32_t)d3 >> 2);                 /* 0x0B8366 */
        d4 = (uint32_t)((int32_t)d4 >> 2);                 /* 0x0B8368 */
        r->d[3] = d3; r->d[4] = d4;
        wr32(m, a3 + 0x2Cu, d3);                           /* 0x0B836A */
        wr32(m, a3 + 0x28u, d4);                           /* 0x0B836E */
        wr32(m, a3 + 0x38u, 0x000B6B0Cu);                  /* 0x0B8372 */
        wr16(m, a3 + 0x3Eu, 0xFFFFu);                      /* 0x0B837A */
        wr16(m, a3 + 0x3Cu, 0u);                           /* 0x0B8380 */
        push_long(m, r, a3);                               /* 0x0B8384 pea (a3) */
        push_long(m, r, 0x000B838Cu);                      /* 0x0B8386 jsr 0x0431AE */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                     /* 0x0B838C */
        d6 = (uint16_t)(d6 + 1u);                          /* 0x0B8392 */
        d1 = (uint16_t)(d1 + d7);                          /* 0x0B8394 */
        r->d[6] = set_word(r->d[6], d6);
        r->d[1] = set_word(r->d[1], d1);
        if ((int16_t)d1 > 0x0080)                          /* 0x0B8396-0x0B839A */
            break;
    }
    if (rd8(m, a5 - 0x7E62u) == 0u &&                      /* 0x0B839E */
        rd8(m, a5 + 0x21Cu) != 0u &&                       /* 0x0B83A4 */
        rd8(m, a5 - 0x326Bu) != 2u)                        /* 0x0B83AA */
        goto out;                                          /* 0x0B83B2-0x0B83BE 0x53 != 0x8B */
    wr16(m, a5 - 0x32B4u, 0x53u);                          /* 0x0B83C0 */
    push_word(m, r, 0x53u);                                /* 0x0B83C6 */
    push_long(m, r, 0x000B83D0u);                          /* 0x0B83CA jsr 0x0F42E6 */
    if (Bb_0F42E6(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                         /* 0x0B83D0 */
out:
    r->d[0] = sv0; r->d[1] = sv1; r->d[3] = sv3; r->d[4] = sv4; /* 0x0B83D2 */
    r->d[6] = sv6; r->d[7] = sv7; r->a[0] = sva0; r->a[3] = sva3;
    r->a[7] = sp + 4u;                                     /* 0x0B83D6 rts */
    return 0;
}
