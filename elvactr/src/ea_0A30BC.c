/* ROM 0x0A30BC: draw a framed window into the 0x61C000 character plane around
 * the {x word, y word} record passed as arg4. 0x0A30BC is a 4-byte
 * `ori.b #$0,d0` (condition codes only) that falls into the shared body at
 * 0x0A30C0; the body saves D0-D5/A0-A1, so only the tile table changes.
 *
 * Args (SP+4..): word w, word h, word attr, long ptr. Tile origin is
 * (ptr[0], ptr[1]); attr << 9 is OR-ed into the low byte of every written tile.
 *
 *   0A30BC  ori.b #$0,d0
 *   0A30C0  movem.l d0-d5/a0-a1,-(a7)
 *   0A30C4  d2 = w, d3 = h, d4 = attr, a0 = ptr
 *   0A30D4  d0 = ptr[0], d1 = ptr[1]
 *   0A30D8  a0 = 0x61C000 + 2*ptr[0] + 128*ptr[1]
 *   0A30EA  d0 = 2*(w-1), d1 = 128*(h-1)
 *   0A30F6  a1 = a0+2, d2 = w-3
 *   0A3100  header row: w-2 cells at (a1)+ and the same cells of the last row
 *           at (a1,d1.w); a cell whose low byte is already >= 0x20 (signed) is
 *           kept, anything else is overwritten
 *   0A3118  middle rows (h-3 of them): tiles 3 at (a1) and (a1,d0.w), the
 *           inside of the row cleared to 0
 *   0A313E  closing row: tiles 4/4|0x8000 at (a0)/(a0,d1.w), then a0 += d0 and
 *           tiles 5/5|0x8000 on the last column (5 only if the cell is blank)
 *   0A316E  movem.l (a7)+,d0-d5/a0-a1 ; rts */
#include "ea_auto.h"

/* (An,Dn.w): the 16-bit index is sign-extended before it is added. */
static uint32_t ea_idx(uint32_t a, uint16_t d)
{
    return a + (uint32_t)(int32_t)(int16_t)d;
}

int Ea_0A30BC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t e = r->a[7];                  /* entry SP: args at e+4.. */
    uint16_t d0, d1, d2, d3, d4, d5;
    uint32_t a0, a1;

    /* 0x0A30BC ori.b #$0,d0: only the condition codes move, D0 is unchanged. */

    /* 0x0A30C0 movem.l d0-d5/a0-a1,-(a7) */
    r->a[7] = e - 32u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->a[0]);
    wr32(m, r->a[7] + 28u, r->a[1]);

    d2 = rd16(m, e + 4u);                        /* 0x0A30C4 move.w $24(a7),d2 */
    d3 = rd16(m, e + 6u);                        /* 0x0A30C8 move.w $26(a7),d3 */
    d4 = rd16(m, e + 8u);                        /* 0x0A30CC move.w $28(a7),d4 */
    a0 = rd32(m, e + 0x0Au);                     /* 0x0A30D0 movea.l $2a(a7),a0 */
    d0 = rd16(m, a0);                            /* 0x0A30D4 move.w (a0)+,d0 */
    d1 = rd16(m, a0 + 2u);                       /* 0x0A30D6 move.w (a0)+,d1 */
    a0 = 0x0061C000u;                            /* 0x0A30D8 lea.l $61c000,a0 */
    d0 = (uint16_t)(d0 + d0);                    /* 0x0A30DE add.w d0,d0 */
    d1 = (uint16_t)(d1 << 7);                    /* 0x0A30E0 lsl.w #$7,d1 */
    a0 = ea_idx(a0, d0);                         /* 0x0A30E2 adda.w d0,a0 */
    a0 = ea_idx(a0, d1);                         /* 0x0A30E4 adda.w d1,a0 */
    d4 = (uint16_t)(d4 << 8);                    /* 0x0A30E6 lsl.w #$8,d4 */
    d4 = (uint16_t)(d4 << 1);                    /* 0x0A30E8 lsl.w #$1,d4 */

    d0 = d2;                                     /* 0x0A30EA move.w d2,d0 */
    d1 = d3;                                     /* 0x0A30EC move.w d3,d1 */
    d0 = (uint16_t)(d0 - 1u);                    /* 0x0A30EE subq.w #$1,d0 */
    d1 = (uint16_t)(d1 - 1u);                    /* 0x0A30F0 subq.w #$1,d1 */
    d0 = (uint16_t)(d0 + d0);                    /* 0x0A30F2 add.w d0,d0 */
    d1 = (uint16_t)(d1 << 7);                    /* 0x0A30F4 lsl.w #$7,d1 */
    a1 = a0 + 2u;                                /* 0x0A30F6 lea.l $2(a0),a1 */
    d2 = (uint16_t)(d2 - 3u);                    /* 0x0A30FA subq.w #$3,d2 */
    d4 = (uint16_t)((d4 & 0xFF00u) | 0x02u);     /* 0x0A30FC move.b #$2,d4 */

    /* 0x0A3100..0x0A3114: header row, d2+1 cells, mirrored on the last row. */
    for (;;) {
        d5 = rd16(m, a1);                        /* 0x0A3100 move.w (a1),d5 */
        if ((int8_t)(uint8_t)(d5 & 0xFFu) < 0x20) /* 0x0A3102 cmpi.b #$20 ; bge.w */
            wr16(m, a1, d4);                     /* 0x0A310A move.w d4,(a1) */
        wr16(m, ea_idx(a1, d1), d4);             /* 0x0A310C move.w d4,(a1,d1.w) */
        a1 += 2u;                                /* 0x0A3110 lea.l $2(a1),a1 */
        if (d2 == 0u)                            /* 0x0A3114 dbra d2 */
            break;
        d2 = (uint16_t)(d2 - 1u);
    }

    /* 0x0A3118..0x0A313A: middle rows, d3+1 of them. */
    a1 = a0 + 0x80u;                             /* 0x0A3118 lea.l $80(a0),a1 */
    d3 = (uint16_t)(d3 - 3u);                    /* 0x0A311C subq.w #$3,d3 */
    for (;;) {
        d4 = (uint16_t)((d4 & 0xFF00u) | 0x03u); /* 0x0A311E move.b #$3,d4 */
        wr16(m, a1, d4);                         /* 0x0A3122 move.w d4,(a1) */
        wr16(m, ea_idx(a1, d0), d4);             /* 0x0A3124 move.w d4,(a1,d0.w) */
        d2 = 2u;                                 /* 0x0A3128 move.w #$2,d2 */
        for (;;) {
            wr16(m, ea_idx(a1, d2), 0u);         /* 0x0A312C clr.w (a1,d2.w) */
            d2 = (uint16_t)(d2 + 2u);            /* 0x0A3130 addq.w #$2,d2 */
            if (!((int16_t)d2 < (int16_t)d0))    /* 0x0A3132 cmp.w d0,d2 ; blt */
                break;
        }
        a1 += 0x80u;                             /* 0x0A3136 lea.l $80(a1),a1 */
        if (d3 == 0u)                            /* 0x0A313A dbra d3 */
            break;
        d3 = (uint16_t)(d3 - 1u);
    }

    /* 0x0A313E..0x0A316A: closing row and last column.
     * bset/bclr.b #$f on a data register act on bit 15 of the long, and the
     * move.b only rewrites the low byte, so the <<9 attribute in the high
     * byte survives. */
    d4 = (uint16_t)((d4 & 0xFF00u) | 0x04u);     /* 0x0A313E move.b #$4,d4 */
    wr16(m, a0, d4);                             /* 0x0A3142 move.w d4,(a0) */
    d4 = (uint16_t)(d4 | 0x8000u);               /* 0x0A3144 bset.b #$f,d4 */
    wr16(m, ea_idx(a0, d1), d4);                 /* 0x0A3148 move.w d4,(a0,d1.w) */
    d4 = (uint16_t)(d4 & 0x7FFFu);               /* 0x0A314C bclr.b #$f,d4 */
    a0 = ea_idx(a0, d0);                         /* 0x0A3150 adda.w d0,a0 */
    d4 = (uint16_t)((d4 & 0xFF00u) | 0x05u);     /* 0x0A3152 move.b #$5,d4 */
    d4 = (uint16_t)(d4 & 0x7FFFu);               /* 0x0A3156 bclr.b #$f,d4 */
    d5 = rd16(m, a0);                            /* 0x0A315A move.w (a0),d5 */
    if ((int8_t)(uint8_t)(d5 & 0xFFu) < 0x20)    /* 0x0A315C cmpi.b #$20 ; bge.w */
        wr16(m, a0, d4);                         /* 0x0A3164 move.w d4,(a0) */
    d4 = (uint16_t)(d4 | 0x8000u);               /* 0x0A3166 bset.b #$f,d4 */
    wr16(m, ea_idx(a0, d1), d4);                 /* 0x0A316A move.w d4,(a0,d1.w) */

    /* 0x0A316E movem.l (a7)+,d0-d5/a0-a1 ; 0x0A3172 rts */
    r->d[0] = rd32(m, e - 32u + 0u);
    r->d[1] = rd32(m, e - 32u + 4u);
    r->d[2] = rd32(m, e - 32u + 8u);
    r->d[3] = rd32(m, e - 32u + 12u);
    r->d[4] = rd32(m, e - 32u + 16u);
    r->d[5] = rd32(m, e - 32u + 20u);
    r->a[0] = rd32(m, e - 32u + 24u);
    r->a[1] = rd32(m, e - 32u + 28u);
    r->a[7] = e + 4u;
    return 0;
}
