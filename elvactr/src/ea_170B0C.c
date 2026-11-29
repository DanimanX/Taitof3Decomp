/* ROM 0x170B0C: one player's character/name-select panel driver.  A0/A1 pick
 * the per-player descriptor and input-shadow out of two ROM pointer tables,
 * A2 points at the 0x1712F0 item table and A3 at the 12-byte name buffer at
 * A5+0x4E3A.  Depending on the panel state (word at +4) it moves the cursor
 * within the 10x6 item grid, refuses cells whose item-table long is negative,
 * toggles the 3 name letters and then draws the panel text through the
 * 0x1710C4 glyph helper (three strings) plus the cursor sprite at the end. */
#include "ea_auto.h"

#define TBL_A0   0x170DF8u   /* long table addressed from 0x170B0E+0x2EA */
#define TBL_A1   0x170E00u   /* long table addressed from 0x170B16+0x2EA */
#define ITEM_TBL 0x1712F0u   /* a2: 0x1712F0(pc) */
#define GLYPH    0x171472u   /* a1 inside 0x1710C4: 6-byte glyph records */
#define CUR_GLYPH 0x170E14u  /* long cursor glyphs, indexed by D1.w*4 */
#define CUR_WIDE  0x170E20u  /* word table, indexed by D1.w*2 */
#define PANEL_WIDE 0x170E10u /* item-name width word, indexed by D0.w*2 */

/* Sign-extend the low word of a register value, as a .w index does. */
static uint32_t sext16(uint32_t v)
{
    return (uint32_t)(int32_t)(int16_t)(uint16_t)v;
}

/* ROM 0x171140..0x17126E: eight copies of the same ring emitter.  Ring n has
 * its free count at A5+0x1CF0+2n and its write pointer at A5+0x1D00+4n.  A
 * record is 7 words (2 zero, D2, D1, D0, 2 zero) followed by the glyph long. */
static void s_ring_put(const f3mem_t *m, uint32_t a5, unsigned ring,
                       uint16_t d0, uint16_t d1, uint16_t d2, uint32_t glyph)
{
    uint32_t cnt = a5 + 0x1CF0u + 2u * ring;
    uint32_t ptr = a5 + 0x1D00u + 4u * ring;
    uint32_t a3;

    if (rd16(m, cnt) == 0u)                            /* tst.w ; beq rts */
        return;
    a3 = rd32(m, ptr);
    a3 -= 2u; wr16(m, a3, 0u);
    a3 -= 2u; wr16(m, a3, 0u);
    a3 -= 2u; wr16(m, a3, d2);
    a3 -= 2u; wr16(m, a3, d1);
    a3 -= 2u; wr16(m, a3, d0);
    a3 -= 2u; wr16(m, a3, 0u);
    a3 -= 2u; wr16(m, a3, 0u);
    a3 -= 4u; wr32(m, a3, glyph);                      /* move.l (a1,d4.w),-(a3) */
    wr16(m, cnt, (uint16_t)(rd16(m, cnt) - 1u));       /* subq.w #1 */
    wr32(m, ptr, a3);                                  /* move.l a3,ptr */
}

/* ROM 0x1710C4: draw one glyph string.  Args (d5,d4,d3,d2,d1,d0,a0) are the
 * words/long the caller pushed; d4 selects the ring, d5 the proportional
 * advance.  D1-D5/A0-A3 are saved and restored, only D0 survives. */
static void s_text_draw(const f3mem_t *m, f3regs_t *r, uint32_t a0,
                        uint16_t d0, uint16_t d1, uint16_t d2, uint16_t d3,
                        uint16_t d4, uint16_t d5)
{
    unsigned ring = (unsigned)(d4 & 7u);               /* (a2,d4.w*4) */
    uint32_t str = a0;

    d0 = (uint16_t)(d0 - 5u);                          /* subq.w #5,d0 */
    d0 = (uint16_t)(d0 - d3);                          /* sub.w d3,d0 */
    for (;;) {
        uint32_t ch = rd8(m, str);
        uint16_t idx;

        str++;                                          /* move.b (a0)+,d4 */
        if (ch == 0u)
            break;
        idx = (uint16_t)(ch * 6u);                      /* mulu.w #6,d4 */
        if (d5 != 0u)
            d0 = (uint16_t)(d0 + rd16(m, GLYPH + sext16(idx) + 4u));
        else
            d0 = (uint16_t)(d0 + 5u);                   /* addq.w #5,d0 */
        d0 = (uint16_t)(d0 + d3);                       /* add.w d3,d0 */
        s_ring_put(m, r->a[5], ring, d0, d1, d2,
                   rd32(m, GLYPH + sext16(idx)));
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;             /* D0 is not restored */
}

int Ea_170B0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, a3;
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w;
    int16_t sw;

    /* 0x170B0C movea.l $2ea(a16,d0.w*4),a0 ; 0x170B14 same table into A1 */
    a0 = rd32(m, TBL_A0 + sext16(r->d[0]) * 4u);
    a1 = rd32(m, TBL_A1 + sext16(r->d[0]) * 4u);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = ITEM_TBL;                                 /* 0x170B1C lea */
    a3 = a5 + 0x4E3Au;                                  /* 0x170B22 lea */

    /* 0x170B26..0x170B30: A3 += sign-extended ((w[A0+6]-1) * 12) */
    d1w = (uint16_t)(rd16(m, a0 + 6u) - 1u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    r->d[1] = (uint32_t)d1w * 12u;                      /* mulu.w #$c,d1 */
    a3 += sext16(r->d[1]);                              /* adda.w d1,a3 */
    r->a[3] = a3;
    if ((int16_t)rd16(m, a0 + 6u) <= 0)                 /* 0x170B32 tst/ble */
        goto done;

    sw = (int16_t)rd16(m, a0 + 4u);
    if (sw > 3)                                         /* 0x170B3A cmpi/bgt */
        goto draw_panel;
    if (sw == 3)                                        /* beq $170be0 */
        goto state3;

    /* ---- states 0..2: vertical wheel of the 10x6 grid, horizontal slider */
    if (rd8(m, a1 + 1u) & 0x01u) {                      /* 0x170B48 btst #0 */
        uint16_t v = (uint16_t)(rd16(m, a0 + 2u) - 1u); /* 0x170B52 subq.w */
        wr16(m, a0 + 2u, v);
        if ((int16_t)v < 0)                             /* 0x170B56 bge */
            wr16(m, a0 + 2u, 5u);                       /* 0x170B5A */
    }
    if (rd8(m, a1 + 1u) & 0x02u) {                      /* 0x170B60 btst #1 */
        uint16_t v = (uint16_t)(rd16(m, a0 + 2u) + 1u); /* 0x170B6A addq.w */
        wr16(m, a0 + 2u, v);
        if ((int16_t)v > 5)                             /* 0x170B6E cmpi/ble */
            wr16(m, a0 + 2u, 0u);                       /* 0x170B78 clr.w */
    }
    /* 0x170B7C: skip cells whose item long is negative (carry borrow) */
    for (;;) {
        d1w = (uint16_t)rd16(m, a0 + 2u);
        r->d[1] = (uint32_t)d1w * 10u;                  /* mulu.w #$a,d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) |
                  (uint16_t)((uint16_t)r->d[1] + rd16(m, a0));
        if ((int32_t)rd32(m, ITEM_TBL + sext16(r->d[1]) * 4u) >= 0)
            break;                                      /* 0x170B86 tst/bge */
        wr16(m, a0, (uint16_t)(rd16(m, a0) - 1u));      /* 0x170B8E */
    }
    /* 0x170B92: left */
    if (rd8(m, a1 + 1u) & 0x04u) {
        uint16_t v = (uint16_t)(rd16(m, a0) - 1u);      /* 0x170B9C subq.w */
        wr16(m, a0, v);
        if ((int16_t)v < 0)
            wr16(m, a0, 9u);                            /* 0x170BA2 */
        for (;;) {
            d1w = (uint16_t)rd16(m, a0 + 2u);
            r->d[1] = (uint32_t)d1w * 10u;
            r->d[1] = (r->d[1] & 0xFFFF0000u) |
                      (uint16_t)((uint16_t)r->d[1] + rd16(m, a0));
            if ((int32_t)rd32(m, ITEM_TBL + sext16(r->d[1]) * 4u) >= 0)
                break;                                  /* 0x170BB4 bmi loop */
            v = (uint16_t)(rd16(m, a0) - 1u);           /* 0x170B9C */
            wr16(m, a0, v);
            if ((int16_t)v < 0)
                wr16(m, a0, 9u);
        }
    }
    /* 0x170BB6: right */
    if (rd8(m, a1 + 1u) & 0x08u) {
        uint16_t v = (uint16_t)(rd16(m, a0) + 1u);      /* 0x170BC0 addq.w */
        wr16(m, a0, v);
        if ((int16_t)v > 9)                             /* 0x170BC2 cmpi/ble */
            wr16(m, a0, 0u);                            /* 0x170BCA clr.w */
        for (;;) {
            d1w = (uint16_t)rd16(m, a0 + 2u);
            r->d[1] = (uint32_t)d1w * 10u;
            r->d[1] = (r->d[1] & 0xFFFF0000u) |
                      (uint16_t)((uint16_t)r->d[1] + rd16(m, a0));
            if ((int32_t)rd32(m, ITEM_TBL + sext16(r->d[1]) * 4u) >= 0)
                break;                                  /* 0x170BDA bmi loop */
            v = (uint16_t)(rd16(m, a0) + 1u);
            wr16(m, a0, v);
            if ((int16_t)v > 9)
                wr16(m, a0, 0u);
        }
    }
    goto accept;                                        /* 0x170BDC bra */

state3:
    /* ---- state 3: only the horizontal name slider */
    if (rd8(m, a1 + 1u) & 0x04u) {                      /* 0x170BE0 btst #2 */
        uint16_t v = (uint16_t)(rd16(m, a0) - 1u);      /* 0x170BEA subq.w */
        wr16(m, a0, v);
        if ((int16_t)v <= 0)                            /* 0x170BEC bgt */
            wr16(m, a0, 9u);                            /* 0x170BF0 */
        for (;;) {
            d1w = (uint16_t)rd16(m, a0 + 2u);
            r->d[1] = (uint32_t)d1w * 10u;
            r->d[1] = (r->d[1] & 0xFFFF0000u) |
                      (uint16_t)((uint16_t)r->d[1] + rd16(m, a0));
            if ((int32_t)rd32(m, ITEM_TBL + sext16(r->d[1]) * 4u) >= 0)
                break;
            v = (uint16_t)(rd16(m, a0) - 1u);
            wr16(m, a0, v);
            if ((int16_t)v <= 0)
                wr16(m, a0, 9u);
        }
    }
    if (rd8(m, a1 + 1u) & 0x08u) {                      /* 0x170C04 btst #3 */
        uint16_t v = (uint16_t)(rd16(m, a0) + 1u);      /* 0x170C0E addq.w */
        wr16(m, a0, v);
        if ((int16_t)v > 9)                             /* 0x170C10 cmpi/ble */
            wr16(m, a0, 1u);                            /* 0x170C18 move.w #1 */
        for (;;) {
            d1w = (uint16_t)rd16(m, a0 + 2u);
            r->d[1] = (uint32_t)d1w * 10u;
            r->d[1] = (r->d[1] & 0xFFFF0000u) |
                      (uint16_t)((uint16_t)r->d[1] + rd16(m, a0));
            if ((int32_t)rd32(m, ITEM_TBL + sext16(r->d[1]) * 4u) >= 0)
                break;
            v = (uint16_t)(rd16(m, a0) + 1u);
            wr16(m, a0, v);
            if ((int16_t)v > 9)
                wr16(m, a0, 1u);
        }
    }

accept:
    /* 0x170C2C: button 4 accepts / adds a name letter */
    if (rd8(m, a1 + 1u) & 0x10u) {
        uint16_t idx;
        uint32_t a4;

        d1w = (uint16_t)rd16(m, a0 + 2u);
        r->d[1] = (uint32_t)d1w * 10u;                  /* mulu.w #$a,d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) |
                  (uint16_t)((uint16_t)r->d[1] + rd16(m, a0));
        idx = (uint16_t)r->d[1];
        a4 = rd32(m, ITEM_TBL + sext16(idx) * 4u);      /* 0x170C40 */
        r->a[4] = a4;
        sw = (int16_t)(int8_t)rd8(m, a4);               /* 0x170C44 cmpi.b #1 */
        if (sw == 1) {
            uint16_t n = (uint16_t)rd16(m, a0 + 4u);    /* 0x170C5A */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | n;
            if (n != 0) {
                wr8(m, a3 + 7u + sext16(n), 0u);        /* 0x170C62 sf.b */
                wr16(m, a0 + 4u, (uint16_t)(n - 1u));   /* 0x170C66 */
            }
        } else if (sw > 1) {
            uint16_t n = (uint16_t)rd16(m, a0 + 4u);    /* 0x170C6E */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | n;
            wr8(m, a3 + 8u + sext16(n), rd8(m, a4));    /* 0x170C72 */
            wr16(m, a0 + 4u, (uint16_t)(n + 1u));       /* 0x170C76 */
            if ((int16_t)(uint16_t)(n + 1u) >= 3) {     /* 0x170C7A blt */
                wr16(m, a0, 4u);                        /* 0x170C84 */
                wr16(m, a0 + 2u, 5u);                   /* 0x170C88 */
            }
        } else {
            wr16(m, a0 + 4u, 4u);                       /* 0x170C50 */
        }
    }

draw_panel:
    /* 0x170C8E: text origin from the grid cursor, then the glyph string */
    d1w = (uint16_t)(rd16(m, a0) * 0x10u);              /* mulu.w #$10,d1 */
    {
        uint32_t d1 = (uint32_t)d1w;
        uint16_t d2w = (uint16_t)(rd16(m, a0 + 2u) * 0x10u);

        d1 = (uint16_t)((uint16_t)(d1 + 0x1Bu) + (uint16_t)(d0w << 2));
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)d1;
        d2w = (uint16_t)(d2w + 0x42u);
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
        d1w = (uint16_t)d1;

        /* 0x170CAA: draw the item name record (0,0,wide,D2,D1,0,0,glyph) */
        if (rd16(m, a5 + 0x1CF8u) != 0u) {
            uint32_t a4 = rd32(m, a5 + 0x1D10u);
            uint32_t wide = rd16(m, PANEL_WIDE + sext16(d0w) * 2u);
            uint32_t glyph = rd32(m, 0x170E26u + sext16(d0w) * 4u);

            r->a[4] = a4;
            a4 -= 2u; wr16(m, a4, 0u);
            a4 -= 2u; wr16(m, a4, 0u);
            a4 -= 2u; wr16(m, a4, (uint16_t)wide);
            a4 -= 2u; wr16(m, a4, d2w);
            a4 -= 2u; wr16(m, a4, d1w);
            a4 -= 2u; wr16(m, a4, 0u);
            a4 -= 2u; wr16(m, a4, 0u);
            a4 -= 4u; wr32(m, a4, glyph);
            wr16(m, a5 + 0x1CF8u, (uint16_t)(rd16(m, a5 + 0x1CF8u) - 1u));
            wr32(m, a5 + 0x1D10u, a4);
        }
        r->d[7] |= 0x01u;                               /* 0x170CD8 ori.b #1,d7 */
    }

    /* 0x170CDC: the panel text, three glyph strings */
    d1w = (uint16_t)((uint16_t)(d0w << 3) + 0xB2u);     /* move/lsl/addi.w */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;

    s_text_draw(m, r, rd32(m, 0x170E26u + sext16(d0w) * 4u),
                0x18u, d1w, rd16(m, 0x170E2Eu + sext16(d0w) * 2u), 4u, 4u, 0u);
    s_text_draw(m, r, a3 + 8u, 0x30u, d1w, 0x18u, 4u, 4u, 0u);

    /* 0x170D3A: the extra name letter slot when the panel is complete */
    if ((int16_t)rd16(m, a0 + 4u) <= 3 &&
        (int16_t)rd16(m, a5 + 0x4E28u) > 0) {
        d0w = (uint16_t)((uint16_t)r->d[0] + 9u);       /* addi.w #$9,d0 */
        s_text_draw(m, r, 0x170E38u, d0w, d1w, 0x18u, 4u, 4u, 0u);
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;             /* 0x170D74 movem.l (a7)+,d0 */

    /* 0x170D78: cursor sprite for this player, two records */
    a0 = rd32(m, 0x170DF0u + sext16(r->d[0]) * 4u);
    r->a[0] = a0;
    d1w = rd16(m, a0 + 0x4Eu);                          /* 0x170D80 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    r->d[2] = (r->d[2] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)((uint16_t)r->d[0] * 0x2Cu) + 0xD5u);
    {
        uint16_t d2w = (uint16_t)r->d[2];

        if (rd16(m, a5 + 0x1CF8u) != 0u) {              /* 0x170D8E */
            uint32_t a4 = rd32(m, a5 + 0x1D10u);
            uint32_t wide = rd16(m, CUR_WIDE + sext16(d1w) * 2u);
            uint32_t glyph = rd32(m, CUR_GLYPH + sext16(d1w) * 4u);

            r->a[4] = a4;
            a4 -= 2u; wr16(m, a4, 0u);
            a4 -= 2u; wr16(m, a4, 0u);
            a4 -= 2u; wr16(m, a4, (uint16_t)wide);
            a4 -= 2u; wr16(m, a4, 0x9Eu);
            a4 -= 2u; wr16(m, a4, d2w);
            a4 -= 2u; wr16(m, a4, 0u);
            a4 -= 2u; wr16(m, a4, 0u);
            a4 -= 4u; wr32(m, a4, glyph);
            wr16(m, a5 + 0x1CF8u, (uint16_t)(rd16(m, a5 + 0x1CF8u) - 1u));
            wr32(m, a5 + 0x1D10u, a4);
        }
        if (rd16(m, a5 + 0x1CF8u) != 0u) {              /* 0x170DBE */
            uint32_t a4 = rd32(m, a5 + 0x1D10u);
            uint32_t wide = rd16(m, CUR_WIDE + sext16(d1w) * 2u);
            uint32_t glyph = rd32(m, CUR_GLYPH + sext16(d1w) * 4u);

            r->a[4] = a4;
            a4 -= 2u; wr16(m, a4, 0u);
            a4 -= 2u; wr16(m, a4, 0u);
            a4 -= 2u; wr16(m, a4, (uint16_t)wide);
            a4 -= 2u; wr16(m, a4, 0x9Du);
            a4 -= 2u; wr16(m, a4, d2w);
            a4 -= 2u; wr16(m, a4, 0u);
            a4 -= 2u; wr16(m, a4, 0u);
            a4 -= 4u; wr32(m, a4, glyph);
            wr16(m, a5 + 0x1CF8u, (uint16_t)(rd16(m, a5 + 0x1CF8u) - 1u));
            wr32(m, a5 + 0x1D10u, a4);
        }
    }

done:
    r->a[7] += 4u;                                      /* 0x170DEE rts */
    return 0;
}
