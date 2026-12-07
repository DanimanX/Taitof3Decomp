/* ROM 0x0CC1BA: per-frame scroll/row blit of the 8+8 tile rows that follow
 * the camera. When the A5+0x1C4B byte is clear it does nothing at all.
 *
 *   0CC1C2  clear A5+0xA24, and when the low 2 bits of the A5-0x6108 long are
 *           set advance the vertical slide: A5+0x1C56 += 0x100, accelerated by
 *           (A5+0x1C56 >> 7) once A5+0x1C52 passes 0x20, then
 *           A5+0x1C52 += A5+0x1C56; A5+0xA3E = A5+0x1C52 + (-1 if the byte at
 *           A5-0x785E has bit 7 set)
 *   0CC204  publish the screen origin: A5-0x7F0A = camera X + A5+0xA3C,
 *           A5-0x7F06 = camera Y + A5+0xA3E
 *   0CC21C  A4 = the 0x40-entry descriptor table at 0x0CC2B0 (bounds {0,0x40}
 *           at A4-8, index 0xFF when out of range)
 *   0CC220  rows A5-0x7F06/16 - 1 down (8 rows) and A5-0x7F06/16 + 0xE up
 *           (8 rows): each row is pushed as (descriptor, 0x612000, 0x22, row,
 *           0x5A) into 0x0C66BC
 *   0CC2A6  rts */

#include "ea_auto.h"

/* 0x0C66BC: copy one descriptor's tile block into gfx RAM. The descriptor is
 * {word rows}{word columns}{row-major longs}; the destination cell of a tile
 * is (row << 8 | column << 2) with row/column biased by the word arguments,
 * and every tile is XORed with the 0x3FF0000 mask of the last argument.
 * D0-D6/A0-A1 are saved and restored, so only gfx RAM changes. */
static void h_0C66BC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    uint32_t d0s = r->d[0], d1s = r->d[1], d2s = r->d[2], d3s = r->d[3];
    uint32_t d4s = r->d[4], d5s = r->d[5], d6s = r->d[6];
    uint32_t a0s = r->a[0], a1s = r->a[1];
    uint32_t a0, a1, d0, d1, d2, d3, d4, d5, d6;

    /* 0x0C66BC movem.l d0-d6/a0-a1,-(a7) */
    r->a[7] = sp - 36u;
    wr32(m, r->a[7] + 0u, d0s);
    wr32(m, r->a[7] + 4u, d1s);
    wr32(m, r->a[7] + 8u, d2s);
    wr32(m, r->a[7] + 12u, d3s);
    wr32(m, r->a[7] + 16u, d4s);
    wr32(m, r->a[7] + 20u, d5s);
    wr32(m, r->a[7] + 24u, d6s);
    wr32(m, r->a[7] + 28u, a0s);
    wr32(m, r->a[7] + 32u, a1s);

    a0 = rd32(m, r->a[7] + 0x28u);                   /* 0x0C66C0 a0 = arg0 */
    a1 = rd32(m, r->a[7] + 0x2Cu);                   /* 0x0C66C4 a1 = arg1 */
    d1 = set_word(d1s, rd16(m, r->a[7] + 0x32u));    /* 0x0C66C8 */
    d6 = rd32(m, r->a[7] + 0x34u) & 0x03FF0000u;     /* 0x0C66CC/0x0C66D0 */
    d0 = set_word(d0s, rd16(m, r->a[7] + 0x30u));    /* 0x0C66E4 */

    d3 = set_word(d3s, rd16(m, a0));                 /* 0x0C66D6 move.w (a0)+,d3 */
    a0 += 2u;
    /* 0x0C66D8/0x0C66DA: move.l (a0),d2 then move.w (a0)+,d2 duplicates the
     * column word in both halves of D2. */
    d2 = ((uint32_t)rd16(m, a0) << 16) | (uint32_t)rd16(m, a0);
    a0 += 2u;
    d2 -= 0x00010001u;                               /* 0x0C66DC subi.l */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 1u)); /* 0x0C66E2 subq.w */

    for (;;) {
        /* 0x0C66E4 is the outer loop head: D0 and the D4 bit field are rebuilt
         * for every source row. */
        d0 = set_word(d0, rd16(m, r->a[7] + 0x30u)); /* 0x0C66E4 move.w $30(a7),d0 */
        d4 = 0u;                                     /* 0x0C66E8 moveq #0,d4 */
        d4 |= ((d1 & 0x1Fu) << 8);                   /* 0x0C66EA bfins {19:5} */
        for (;;) {
            d4 = (d4 & ~0x00FCu) | ((d0 & 0x3Fu) << 2); /* 0x0C66EE bfins {24:6} */
            d5 = rd32(m, a0);                        /* 0x0C66F2 move.l (a0)+,d5 */
            a0 += 4u;
            d5 ^= d6;                                /* 0x0C66F4 eor.l */
            wr32(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d4, d5); /* 0x0C66F6 */
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u)); /* 0x0C66FA */
            d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 1u)); /* 0x0C66FC dbra d2 */
            if ((uint16_t)d2 == 0xFFFFu)
                break;
        }
        d0 = d2;                                     /* 0x0C6700 move.l d2,d0 */
        d0 = (d0 << 16) | (d0 >> 16);                /* 0x0C6702 swap d0 */
        d2 = set_word(d2, (uint16_t)d0);             /* 0x0C6704 move.w d0,d2 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u)); /* 0x0C6706 */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 1u)); /* 0x0C6708 dbra d3 */
        if ((uint16_t)d3 == 0xFFFFu)
            break;
    }

    r->d[0] = d0s;                                   /* 0x0C670C movem.l (a7)+ */
    r->d[1] = d1s;
    r->d[2] = d2s;
    r->d[3] = d3s;
    r->d[4] = d4s;
    r->d[5] = d5s;
    r->d[6] = d6s;
    r->a[0] = a0s;
    r->a[1] = a1s;
    r->a[7] = sp + 4u;                               /* 0x0C6710 rts */
}

/* 0x0CC2B0 descriptor index of the row word D6: cmp2.w {0,0x40} at A4-8. */
static uint32_t row_descriptor(const f3mem_t *m, uint32_t a4, uint16_t row)
{
    uint32_t idx = (uint16_t)row;
    int16_t lo = (int16_t)rd16(m, a4 - 8u), hi = (int16_t)rd16(m, a4 - 6u);
    int16_t v = (int16_t)(uint16_t)row;

    if (v < lo || v > hi)                            /* 0x0CC232 cmp2.w / bcc */
        idx = 0xFFu;                                 /* 0x0CC23A moveq #$ff,d4 */
    return rd32(m, a4 + 4u * (uint32_t)(int32_t)(int16_t)(uint16_t)idx); /* 0x0CC23C */
}

/* 0x0CC246/0x0CC284: push (descriptor, 0x612000, 0x22, row, 0x5A) and call. */
static void blit_row(const f3mem_t *m, f3regs_t *r, uint32_t desc, uint16_t row,
                     uint32_t ret)
{
    push_word(m, r, 0x005Au);
    push_word(m, r, row);
    push_word(m, r, 0x0022u);
    push_long(m, r, 0x00612000u);
    push_long(m, r, desc);
    push_long(m, r, ret);
    h_0C66BC(m, r);
    r->a[7] += 0x0Eu;
}

int Ea_0CC1BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = 0x000CC2B0u;                       /* 0x0CC21C lea.l $cc2b0(pc) */
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];

    /* 0x0CC1BA tst.b $1c4b(a5) ; 0x0CC1BE beq.w $cc2a6 */
    if (rd8(m, a5 + 0x1C4Bu) == 0u)
        goto done;

    wr16(m, a5 + 0x0A24u, 0u);                       /* 0x0CC1C2 clr.w */

    d0 = set_word(d0, (uint16_t)(rd32(m, a5 - 0x6108u) & 0x0003u)); /* 0x0CC1C6 */
    if ((uint16_t)d0 == 0u)                          /* 0x0CC1CE beq.b */
        goto l204;

    wr32(m, a5 + 0x1C56u, rd32(m, a5 + 0x1C56u) + 0x00000100u); /* 0x0CC1D0 */
    if ((int16_t)rd16(m, a5 + 0x1C52u) > 0x0020) {   /* 0x0CC1DE ble.b */
        d0 = rd32(m, a5 + 0x1C56u) >> 7;             /* 0x0CC1E0/0x0CC1E4 */
        wr32(m, a5 + 0x1C56u, rd32(m, a5 + 0x1C56u) + d0); /* 0x0CC1E6 */
    }
    d0 = rd32(m, a5 + 0x1C56u);                      /* 0x0CC1EA */
    wr32(m, a5 + 0x1C52u, rd32(m, a5 + 0x1C52u) + d0); /* 0x0CC1EE */
    d0 = set_word(d0, rd16(m, a5 - 0x785Eu));        /* 0x0CC1F2 */
    /* 0x0CC1F6 tst.b d0 ; 0x0CC1F8 smi.b d0 ; 0x0CC1FA ext.w d0 */
    if ((int8_t)(d0 & 0xFFu) < 0)
        d0 = set_word(d0, 0xFFFFu);
    else
        d0 = set_word(d0, 0x0000u);
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a5 + 0x1C52u))); /* 0x0CC1FC */
    wr16(m, a5 + 0x0A3Eu, (uint16_t)d0);             /* 0x0CC200 */

l204:
    d0 = set_word(d0, (uint16_t)(rd16(m, a5 + 0x1BC4u) + rd16(m, a5 + 0x0A3Cu)));
    wr16(m, a5 - 0x7F0Au, (uint16_t)d0);             /* 0x0CC20C */
    d0 = set_word(d0, (uint16_t)(rd16(m, a5 + 0x1BC6u) + rd16(m, a5 + 0x0A3Eu)));
    wr16(m, a5 - 0x7F06u, (uint16_t)d0);             /* 0x0CC218 */

    r->a[4] = a4;

    /* 0x0CC220..0x0CC25E: the 8 rows below the camera, walking down. */
    d7 = set_word(d7, rd16(m, a5 - 0x7F06u));
    d7 = set_word(d7, (uint16_t)((int16_t)(uint16_t)d7 >> 4));
    d6 = set_word(d6, (uint16_t)d7);
    d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u));
    d6 = set_word(d6, (uint16_t)((uint16_t)d6 - 0x001Eu));
    d5 = 7u;                                         /* 0x0CC22E moveq #$7,d5 */
    for (;;) {
        d4 = row_descriptor(m, a4, (uint16_t)d6);    /* 0x0CC230..0x0CC23C */
        blit_row(m, r, d4, (uint16_t)d7, 0x0CC256u); /* 0x0CC240..0x0CC252 */
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 - 1u)); /* 0x0CC25A */
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u)); /* 0x0CC25C */
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 - 1u)); /* 0x0CC25E dbra */
        if ((uint16_t)d5 == 0xFFFFu)
            break;
    }

    /* 0x0CC262..0x0CC2A2: the 8 rows above the camera, walking up. */
    d7 = set_word(d7, rd16(m, a5 - 0x7F06u));
    d7 = set_word(d7, (uint16_t)((int16_t)(uint16_t)d7 >> 4));
    d6 = set_word(d6, (uint16_t)d7);
    d7 = set_word(d7, (uint16_t)((uint16_t)d7 + 0x000Eu));
    d6 = set_word(d6, (uint16_t)((uint16_t)d6 - 0x000Fu));
    d5 = 7u;                                         /* 0x0CC272 moveq #$7,d5 */
    for (;;) {
        d4 = row_descriptor(m, a4, (uint16_t)d6);    /* 0x0CC274..0x0CC280 */
        blit_row(m, r, d4, (uint16_t)d7, 0x0CC29Au); /* 0x0CC284..0x0CC296 */
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 + 1u)); /* 0x0CC29E */
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 + 1u)); /* 0x0CC2A0 */
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 - 1u)); /* 0x0CC2A2 dbra */
        if ((uint16_t)d5 == 0xFFFFu)
            break;
    }

done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[7] += 4u;                                   /* 0x0CC2A6 rts */
    return 0;
}
