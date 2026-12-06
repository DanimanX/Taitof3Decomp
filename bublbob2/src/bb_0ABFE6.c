/* ROM 0x0ABFE6: item A4 enters state 0x4A: run 0x0AC334 bonus-table setup,
 * Fixed (stack pass 2): writes the 0x0AC334 movem.l d0-d4/a1-a3 frame.
 * point +0x2C at A5-0x0FD8, clear +0x28, set A5+0x6CE6 = 0xFF, run 0x0B045E,
 * set tile +4 = d2, clear bit 2 of (A4), timer 0x78, and set display bits. */
#include "bb_auto.h"

/* ROM 0x0AC334: clear 100 bonus slots at A5-0x0FD8, copy active players'
 * bonus/letter tables and level targets into A5+0x6AA8..0x6CE0. */
static int h_0AC334(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = a5 - 0x0FD8u;                /* 0x0AC33C..0x0AC340 */
    int d0, d3;

    push_movem(m, r, 0x0E1Fu);                 /* Whalefix: 0x0AC334 movem.l d0-d4/a1-a3,-(a7) */

    for (d0 = 0x63; d0 >= 0; d0--) {           /* 0x0AC338..0x0AC34E */
        wr32(m, a1, 0x00065860u);
        a1 += 0x0Au;
    }
    wr32(m, a5 + 0x6CB4u, 0u);                 /* 0x0AC352 */
    for (d0 = 1; d0 >= 0; d0--) {              /* 0x0AC356..0x0AC3F4 */
        if (rd8(m, a5 - 0x3280u + (uint32_t)d0) == 2u) { /* 0x0AC35A */
            uint32_t p, a3, a2;
            uint16_t d1, d2;

            wr8(m, a5 + 0x6CB4u + (uint32_t)d0, 2u); /* 0x0AC366 */
            p = rd32(m, 0x000AC7C0u + (uint32_t)d0 * 4u); /* 0x0AC36E */
            d1 = (uint16_t)((rd16(m, p + 0x6Eu) + rd16(m, p + 0x66u)) & 0x000Fu); /* 0x0AC374..0x0AC37C */
            a3 = rd32(m, 0x000AC4C8u + (uint32_t)d1 * 4u); /* 0x0AC380 */
            a1 = rd32(m, 0x000AC438u + (uint32_t)d0 * 4u); /* 0x0AC386 */
            for (d3 = 0x0F; d3 >= 0; d3--) {   /* 0x0AC38E..0x0AC3AA */
                uint32_t d4 = (uint32_t)((d0 << 4) + d3);

                wr8(m, a5 + 0x6CBCu + d4, rd8(m, a3 + (uint32_t)d3)); /* 0x0AC398 */
                wr32(m, a5 + 0x6AA8u + d4 * 4u, rd32(m, 0x000AC588u + d4 * 4u)); /* 0x0AC3A0 */
            }
            d2 = (uint16_t)(rd8(m, a5 + 0x0272u + (uint32_t)d0) + 1u); /* 0x0AC3AE..0x0AC3B6 */
            if (d2 > 9u)                       /* 0x0AC3B8..0x0AC3BE */
                d2 = 9u;
            wr8(m, a5 + 0x6CDCu + (uint32_t)d0, (uint8_t)d2); /* 0x0AC3C2 */
            a2 = a1 + 8u;                      /* 0x0AC3C8..0x0AC3CA */
            wr32(m, a2, rd32(m, 0x000AC448u + (uint32_t)d1 * 4u)); /* 0x0AC3CE */
            wr8(m, a5 + 0x6CBEu + (uint32_t)(d0 << 4), rd8(m, 0x000AC434u + (uint32_t)d0)); /* 0x0AC3D8 */
            a2 += 8u;                          /* 0x0AC3E0 */
            wr32(m, a2, rd32(m, 0x000AC488u + (uint32_t)d2 * 4u)); /* 0x0AC3E4 */
            a2 += 8u;                          /* 0x0AC3EA */
            wr32(m, a2, rd32(m, 0x000AC488u + (uint32_t)d2 * 4u)); /* 0x0AC3EE */
        }
    }
    for (d0 = 0x1A; d0 >= 0; d0--)             /* 0x0AC3F8..0x0AC406 */
        wr32(m, a5 + 0x6B28u + (uint32_t)d0 * 4u, rd32(m, 0x000AC608u + (uint32_t)d0 * 4u));
    {
        uint16_t idx = (uint16_t)((rd8(m, a5 + 0x6CEDu) & 1u) * 2u + rd16(m, a5 - 0x3272u)); /* 0x0AC40A..0x0AC414 */
        uint16_t k = rd16(m, 0x000AC528u + (uint32_t)(int32_t)(int16_t)idx * 2u); /* 0x0AC418 */

        wr32(m, a5 + 0x6B94u, rd32(m, 0x000AC508u + (uint32_t)(int32_t)(int16_t)k * 4u)); /* 0x0AC41E */
        wr32(m, a5 + 0x6B58u, rd32(m, 0x000AC488u + (uint32_t)(int32_t)(int16_t)k * 4u)); /* 0x0AC426 */
    }
    r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x0AC42E movem.l (a7)+,d0-d4/a1-a3 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[1] = rd32(m, r->a[7] + 20u);
    r->a[2] = rd32(m, r->a[7] + 24u);
    r->a[3] = rd32(m, r->a[7] + 28u);
    r->a[7] += 32u;
    r->a[7] += 4u;                             /* 0x0AC430 rts */
    return 0;
}

/* ROM 0x0B045E: for each active player (state == 2), set +0x6C = 0xFFFF. */
static int h_0B045E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int d0;

    for (d0 = 1; d0 >= 0; d0--) {              /* 0x0B045E..0x0B047C */
        if (rd8(m, a5 - 0x3280u + (uint32_t)d0) == 2u) { /* 0x0B0462 */
            uint32_t d1 = ((r->d[1] & 0xFFFF0000u) | (uint16_t)d0) << 7; /* 0x0B0470..0x0B0472 */
            uint32_t a1 = (a5 - 0x36B8u) + (uint32_t)(int32_t)(int16_t)d1; /* 0x0B046C..0x0B0474 */

            r->d[1] = d1;
            r->a[1] = a1;
            wr16(m, a1 + 0x6Cu, 0xFFFFu);      /* 0x0B0476 */
        }
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
    r->a[7] += 4u;                             /* 0x0B0480 rts */
    return 0;
}

int Bb_0ABFE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a1 = a5 - 0x0FD8u;

    push_long(m, r, 0x000ABFEAu);              /* 0x0ABFE6 bsr.w 0xac334 */
    if (h_0AC334(m, r) < 0)
        return -1;
    r->a[1] = a1;                              /* 0x0ABFEA..0x0ABFEE */
    wr32(m, a4 + 0x2Cu, a1);                   /* 0x0ABFF2 */
    wr32(m, a4 + 0x28u, 0u);                   /* 0x0ABFF6 */
    wr8(m, a5 + 0x6CE6u, 0xFFu);               /* 0x0ABFFA */
    push_long(m, r, 0x000AC004u);              /* 0x0ABFFE jsr 0xb045e */
    if (h_0B045E(m, r) < 0)
        return -1;
    wr8(m, a4 + 0x24u, 0x4Au);                 /* 0x0AC004 */
    wr16(m, a4 + 4u, (uint16_t)r->d[2]);       /* 0x0AC00A */
    wr8(m, a4, (uint8_t)(rd8(m, a4) & ~0x04u)); /* 0x0AC00E */
    wr16(m, a4 + 0x26u, 0x0078u);              /* 0x0AC012 */
    wr8(m, a4 + 1u, (uint8_t)(rd8(m, a4 + 1u) | 0x80u)); /* 0x0AC018 bra 0xabfc6 */
    wr8(m, a4 + 2u, (uint8_t)(rd8(m, a4 + 2u) | 0x40u)); /* 0x0ABFCC */
    r->a[7] += 4u;                             /* 0x0ABFD2 rts */
    return 0;
}
