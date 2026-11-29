/* ROM 0x0A31B2: draw one column of the stage-end text banner from a list of
 * strings, with a vertical wrap position and an optional second shadow row.
 *
 * Arguments (word, word, word, long, long at 4/6/8/0xA/0xE(SP)):
 *   D2 = row count / wrap height, D3 = text attribute, D4 = shadow attribute,
 *   A0 = the {x word, y word, ...} position list, A1 = the string pointer list
 *   (the first long is the cell the wrap word lives in, the rest follow).
 *
 *   0A31B2  save D1-D5/A0-A2, load the arguments
 *   0A31CA  D0 = position x, D1 = position y, A2 = the wrap cell
 *   0A31D0  with flag bit 0 set: the wrap word counts down and reloads with D2
 *           when it goes below zero
 *   0A31E6  with flag bit 1 set: it counts up and wraps back by D2
 *   0A31FA  write the first cell: x = 1 + position x, y = 1 + position y +
 *           wrap word; walk the string list with the row/column address
 *           0x61C000 + y*0x80 + x*2 (two bytes per cell)
 *   0A323E  when the running address equals the wrap-derived address the same
 *           row is drawn again with attribute D4 and the string 0x0A3292
 *   0A3278  D0 = 0, or with flag bit 4 the long at A1 + wrap*8 + 4 */
#include "ea_auto.h"

/* 0x69F4 is Text_DrawString, already translated. Its accepted C version does
 * not restore SP (only D0-D1/A0-A1 are compared for it), so the caller resets
 * SP to what the ROM's rts leaves: the three arguments, return address gone. */
static void draw_string(const f3mem_t *m, f3regs_t *r, uint32_t dst,
                        uint32_t src, uint16_t attr, uint32_t ret)
{
    const uint32_t sp = r->a[7];

    push_word(m, r, attr);
    push_long(m, r, dst);
    push_long(m, r, src);
    push_long(m, r, ret);
    Ea_0069F4(m, r);
    r->a[7] = sp - 0x0Au;
}

int Ea_0A31B2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5];
    uint32_t a0, a1, a2;
    uint16_t w;

    /* 0x0A31B2 movem.l d1-d5/a0-a2,-(a7) */
    r->a[7] = sp - 32u;
    wr32(m, r->a[7] + 0u, d1);
    wr32(m, r->a[7] + 4u, d2);
    wr32(m, r->a[7] + 8u, d3);
    wr32(m, r->a[7] + 12u, d4);
    wr32(m, r->a[7] + 16u, d5);
    wr32(m, r->a[7] + 20u, r->a[0]);
    wr32(m, r->a[7] + 24u, r->a[1]);
    wr32(m, r->a[7] + 28u, r->a[2]);

    d2 = set_word(d2, rd16(m, r->a[7] + 0x24u));     /* 0x0A31B6 */
    d3 = set_word(d3, rd16(m, r->a[7] + 0x26u));     /* 0x0A31BA */
    d4 = set_word(d4, rd16(m, r->a[7] + 0x28u));     /* 0x0A31BE */
    a0 = rd32(m, r->a[7] + 0x2Au);                   /* 0x0A31C2 */
    a1 = rd32(m, r->a[7] + 0x2Eu);                   /* 0x0A31C6 */
    r->a[0] = a0;
    r->a[1] = a1;

    d0 = set_word(d0, rd16(m, a0));                  /* 0x0A31CA move.w (a0)+,d0 */
    a0 += 2u;
    d1 = set_word(d1, rd16(m, a0));                  /* 0x0A31CC move.w (a0)+,d1 */
    a0 += 2u;
    a2 = rd32(m, a1);                                /* 0x0A31CE movea.l (a1)+,a2 */
    a1 += 4u;
    r->a[2] = a2;

    /* 0x0A31D0 btst.b #$0,-$7f47(a5) */
    if ((rd8(m, a5 - 0x7F47u) & 0x01u) != 0u) {
        w = (uint16_t)(rd16(m, a2) - 1u);            /* 0x0A31DA subq.w #1,(a2) */
        wr16(m, a2, w);
        if ((int16_t)w < 0)                          /* 0x0A31E0 bge.w */
            wr16(m, a2, (uint16_t)(rd16(m, a2) + (uint16_t)d2)); /* 0x0A31E4 */
    }
    /* 0x0A31E6 btst.b #$1,-$7f47(a5) */
    if ((rd8(m, a5 - 0x7F47u) & 0x02u) != 0u) {
        wr16(m, a2, (uint16_t)(rd16(m, a2) + 1u));   /* 0x0A31F0 addq.w #1 */
        /* 0x0A31F2 cmp.w (a2),d2 ; 0x0A31F4 bgt.w $a31fa */
        if ((int16_t)(uint16_t)d2 <= (int16_t)rd16(m, a2))
            wr16(m, a2, (uint16_t)(rd16(m, a2) - (uint16_t)d2)); /* 0x0A31F8 */
    }

    wr16(m, a0, 1u);                                 /* 0x0A31FA move.w #$1,(a0) */
    wr16(m, a0, (uint16_t)(rd16(m, a0) + (uint16_t)d0)); /* 0x0A31FE */
    wr16(m, a0 + 2u, rd16(m, a2));                   /* 0x0A3200 */
    wr16(m, a0 + 2u, (uint16_t)(rd16(m, a0 + 2u) + (uint16_t)d1)); /* 0x0A3204 */
    wr16(m, a0 + 2u, (uint16_t)(rd16(m, a0 + 2u) + 1u)); /* 0x0A3208 */
    a0 = a1;                                         /* 0x0A320C movea.l a1,a0 */
    r->a[0] = a0;
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u)); /* 0x0A320E addq.w #1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u)); /* 0x0A3210 addi.w #1 */
    d5 = set_word(d5, (uint16_t)d1);                 /* 0x0A3214 */
    d5 = set_word(d5, (uint16_t)((uint16_t)d5 + rd16(m, a2))); /* 0x0A3216 */

    for (;;) {
        uint16_t addr;

        /* 0x0A3218 movem.l d0-d1,-(a7) */
        r->a[7] -= 8u;
        wr32(m, r->a[7] + 0u, d0);
        wr32(m, r->a[7] + 4u, d1);
        /* 0x0A321C..0x0A3226: attr, 0x61C000 + (d1 << 7) + d0*2, source. */
        addr = (uint16_t)((uint16_t)((uint16_t)d1 << 7) +
                          (uint16_t)((uint16_t)d0 << 1));
        draw_string(m, r, 0x0061C000u +
                    (uint32_t)(int32_t)(int16_t)addr, rd32(m, a0),
                    (uint16_t)d3, 0x0A3236u);        /* 0x0A321C..0x0A3230 */
        r->a[7] += 0x0Au;                            /* 0x0A3236 lea.l $a(a7),a7 */
        /* 0x0A323A movem.l (a7)+,d0-d1 */
        d0 = rd32(m, r->a[7] + 0u);
        d1 = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        /* 0x0A323E cmp.w d1,d5 ; 0x0A3240 bne.w $a326e */
        if ((uint16_t)d5 == (uint16_t)d1) {
            /* 0x0A3244: the shadow row with the fixed string 0x0A3292. */
            r->a[7] -= 8u;
            wr32(m, r->a[7] + 0u, d0);
            wr32(m, r->a[7] + 4u, d1);
            addr = (uint16_t)((uint16_t)((uint16_t)d1 << 7) +
                              (uint16_t)((uint16_t)d0 << 1));
            draw_string(m, r, 0x0061C000u +
                        (uint32_t)(int32_t)(int16_t)addr, 0x000A3292u,
                        (uint16_t)d4, 0x0A3260u);    /* 0x0A3248..0x0A3260 */
            r->a[7] += 0x0Au;                        /* 0x0A3266 lea.l $a(a7),a7 */
            d0 = rd32(m, r->a[7] + 0u);              /* 0x0A326A movem.l (a7)+,d0-d1 */
            d1 = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
        }

        a0 += 8u;                                    /* 0x0A326E lea.l $8(a0),a0 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u)); /* 0x0A3272 addq.w #1 */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 1u)); /* 0x0A3274 subq.w #1 */
        if ((int16_t)(uint16_t)d2 <= 0)              /* 0x0A3276 bgt.b */
            break;
    }
    r->a[0] = a0;

    d0 = 0u;                                         /* 0x0A3278 moveq #$0,d0 */
    if ((rd8(m, a5 - 0x7F47u) & 0x10u) != 0u) {      /* 0x0A327A beq.w */
        d1 = set_word(d1, rd16(m, a2));              /* 0x0A3284 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 3)); /* 0x0A3286 */
        d0 = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1 +
                  4u);                               /* 0x0A3288 */
    }

    /* 0x0A328C movem.l (a7)+,d1-d5/a0-a2 */
    d1 = rd32(m, r->a[7] + 0u);
    d2 = rd32(m, r->a[7] + 4u);
    d3 = rd32(m, r->a[7] + 8u);
    d4 = rd32(m, r->a[7] + 12u);
    d5 = rd32(m, r->a[7] + 16u);
    a0 = rd32(m, r->a[7] + 20u);
    a1 = rd32(m, r->a[7] + 24u);
    a2 = rd32(m, r->a[7] + 28u);

    r->d[0] = d0;                                    /* only D0 survives the movem */
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] = sp + 4u;                               /* 0x0A3290 rts */
    return 0;
}
