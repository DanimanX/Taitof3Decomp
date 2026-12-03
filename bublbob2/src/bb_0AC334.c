/* ROM 0x0AC334: initialize bonus/tally table entries at A5-0xFD8, per-player
 * tally blocks at A5+0x6AA8..0x6CDC and 0x40EAA8/0x40EAE8, shared tally
 * pointers at A5+0x6B28..0x6B94. */
#include "bb_auto.h"

int Bb_0AC334(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t a1, a2, a3;
    int d0, d3;
    uint16_t d1, d2, d4;

    wr32(m, sp - 32u, r->d[0]);                /* 0x0AC334 movem.l d0-d4/a1-a3,-(a7) */
    wr32(m, sp - 28u, r->d[1]);
    wr32(m, sp - 24u, r->d[2]);
    wr32(m, sp - 20u, r->d[3]);
    wr32(m, sp - 16u, r->d[4]);
    wr32(m, sp - 12u, r->a[1]);
    wr32(m, sp - 8u, r->a[2]);
    wr32(m, sp - 4u, r->a[3]);

    a1 = a5 - 0x107Au + 0xA2u;                 /* 0x0AC33C-0x0AC340 */
    for (d0 = 0x63; d0 >= 0; d0--) {           /* 0x0AC338..0x0AC34E */
        wr32(m, a1, 0x00065860u);
        a1 += 10u;
    }
    wr32(m, a5 + 0x6CB4u, 0u);                 /* 0x0AC352 */
    for (d0 = 1; d0 >= 0; d0--) {              /* 0x0AC356..0x0AC3F4 */
        if (rd8(m, a5 - 0x3280u + (uint32_t)d0) != 2u) /* 0x0AC35A */
            continue;
        wr8(m, a5 + 0x6CB4u + (uint32_t)d0, 2u); /* 0x0AC366 */
        a1 = rd32(m, 0x000AC7C0u + (uint32_t)d0 * 4u); /* 0x0AC36E */
        d1 = (uint16_t)((rd16(m, a1 + 0x6Eu) + rd16(m, a1 + 0x66u)) & 0x0Fu); /* 0x0AC374-0x0AC37C */
        a3 = rd32(m, 0x000AC4C8u + (uint32_t)d1 * 4u); /* 0x0AC380 */
        a1 = rd32(m, 0x000AC438u + (uint32_t)d0 * 4u); /* 0x0AC386 */
        a2 = a1;                               /* 0x0AC38C */
        for (d3 = 0x0F; d3 >= 0; d3--) {       /* 0x0AC38E..0x0AC3AA */
            d4 = (uint16_t)((d0 << 4) + d3);
            wr8(m, a5 + 0x6CBCu + d4, rd8(m, a3 + (uint32_t)d3)); /* 0x0AC398 */
            wr32(m, a5 + 0x6AA8u + (uint32_t)d4 * 4u, rd32(m, 0x000AC588u + (uint32_t)d4 * 4u)); /* 0x0AC3A0 */
        }
        d2 = (uint16_t)(rd8(m, a5 + 0x0272u + (uint32_t)d0) + 1u); /* 0x0AC3AE-0x0AC3B6 */
        if ((int16_t)d2 > 9)                   /* 0x0AC3B8 cmpi.w #9,d2 ; ble */
            d2 = 9u;                           /* 0x0AC3BE */
        wr8(m, a5 + 0x6CDCu + (uint32_t)d0, (uint8_t)d2); /* 0x0AC3C2 */
        a2 = a1 + 8u;                          /* 0x0AC3C8-0x0AC3CA */
        wr32(m, a2, rd32(m, 0x000AC448u + (uint32_t)d1 * 4u)); /* 0x0AC3CE */
        wr8(m, a5 + 0x6CBEu + (uint32_t)(d0 << 4), rd8(m, 0x000AC434u + (uint32_t)d0)); /* 0x0AC3D8 */
        a2 += 8u;                              /* 0x0AC3E0 */
        wr32(m, a2, rd32(m, 0x000AC488u + (uint32_t)(int32_t)(int16_t)d2 * 4u)); /* 0x0AC3E4 */
        a2 += 8u;                              /* 0x0AC3EA */
        wr32(m, a2, rd32(m, 0x000AC488u + (uint32_t)(int32_t)(int16_t)d2 * 4u)); /* 0x0AC3EE */
    }
    for (d0 = 0x1A; d0 >= 0; d0--)             /* 0x0AC3F8..0x0AC406 */
        wr32(m, a5 + 0x6B28u + (uint32_t)d0 * 4u, rd32(m, 0x000AC608u + (uint32_t)d0 * 4u));
    d1 = (uint16_t)(((rd8(m, a5 + 0x6CEDu) & 1u) * 2u) + rd16(m, a5 - 0x3272u)); /* 0x0AC40A-0x0AC414 */
    d1 = rd16(m, 0x000AC528u + (uint32_t)(int32_t)(int16_t)d1 * 2u); /* 0x0AC418 */
    wr32(m, a5 + 0x6B94u, rd32(m, 0x000AC508u + (uint32_t)(int32_t)(int16_t)d1 * 4u)); /* 0x0AC41E */
    wr32(m, a5 + 0x6B58u, rd32(m, 0x000AC488u + (uint32_t)(int32_t)(int16_t)d1 * 4u)); /* 0x0AC426 */

    r->a[7] = sp + 4u;                         /* 0x0AC42E movem.l (a7)+ ; 0x0AC432 rts */
    return 0;
}
