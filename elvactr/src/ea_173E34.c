/* ROM 0x173E34 (case 0x90 of the 0x173CC4 panel loop): format and draw the
 * first "ROUND n:" readout. 0x172602 clamps the 4-bit field 0 of A4+0x14
 * against 0..0xF (step 1, driven by the flags byte at D7), and the result is
 * stored back into the field with bfins. The text is then built in three
 * steps: the code calls through A3 to stamp "ROUND 1:" into the buffer at
 * D4+0x592, 0x172698 appends the two digit glyph words, and 0x174478 formats
 * "( %2.2d)" with the field value and draws it.
 *
 * The enclosing function is a 0x173CC4 loop whose case bodies all jump to the
 * loop tail at 0x173FB6; this capture is an ABORT capture that stops there
 * (F3_INJECT_ABORT=1 F3_EXIT=173FB6), inside one frame, so the translation
 * stops there too. The A3 target is data-driven (jsr (a3)); the recipe pins it
 * to 0x174478 (the same helper the routine calls directly), and any other
 * target returns -1. */
#include "ea_auto.h"

/* 0x172698 (not in ea_auto.h yet): write (count) glyph words of the packed
 * value to the buffer, high part first, then the low three bits with the 0x10
 * base; the 0x18 base marks the padding cells. Args: 4(SP) buffer, 8(SP) value
 * long, 0xC(SP) count long, 0x10(SP) base word. Returns the end pointer. */
static uint32_t Sub_172698(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 4u);                  /* 0x17269C movea.l $10(a7),a0 */
    uint32_t v = rd32(m, sp + 8u);                   /* 0x1726A0 move.l $14(a7),d0 */
    uint32_t cnt = rd32(m, sp + 12u);                /* 0x1726E6 cmp.l $18(a7),d2 */
    uint16_t base = rd16(m, sp + 16u);               /* 0x1726BC move.w $1c(a7),d0 */
    uint32_t d0 = v, d2, d3, d4;

    if ((int32_t)v < 0)                              /* 0x1726A4 bpl */
        d0 = v + 7u;                                 /* 0x1726A6 addq.l #$7 */
    d4 = (uint32_t)((int32_t)d0 >> 3);               /* 0x1726A8 asr.l #$3 */
    d3 = v & 7u;                                     /* 0x1726AC/0x1726AE */
    r->a[1] = a0;                                    /* 0x1726B2 movea.l a0,a1 */
    d2 = 1u;                                         /* 0x1726B4 moveq #$1 */
    for (; d2 <= cnt; d2++) {                        /* 0x1726E2..0x1726EA */
        d4 -= 1u;                                    /* 0x1726B8 subq.l #$1 */
        if ((int32_t)d4 < 0) {                       /* 0x1726BA bmi */
            d0 = (uint32_t)((int32_t)(int16_t)base << 9); /* 0x1726BC..0x1726D6 */
            r->d[1] = 9u;                            /* 0x1726C2 moveq #$9,d1 */
            d0 += d3;
            d0 += 0x10u;
            wr16(m, a0, (uint16_t)d0);               /* 0x1726DE move.w d0,(a0) */
            d3 = 0u;                                 /* 0x1726E0 moveq #$0,d3 */
        } else {
            d0 = (uint32_t)((int32_t)(int16_t)base << 9); /* 0x1726BC..0x1726C6 */
            r->d[1] = 9u;                            /* 0x1726D4 moveq #$9,d1 */
            d0 += 0x18u;                             /* 0x1726C6 addi.w #$18 */
            wr16(m, a0, (uint16_t)d0);               /* 0x1726CA move.w d0,(a0) */
        }
        a0 += 2u;                                    /* 0x1726E2 addq.l #$2,a0 */
    }
    r->a[0] = a0;                                    /* 0x1726B2/0x1726E2 a0 walks the buffer */
    d0 = a0;                                         /* 0x1726EC move.l a0,d0 */
    r->d[0] = d0;
    r->a[7] = sp + 4u;                               /* 0x1726F2 rts */
    return d0;
}

/* 0x174478 (not in ea_auto.h yet): format 0xE(a6) with the varargs at 0x12(a6)
 * into a 0x40-byte buffer and draw it with 0x69F4 at ($8(a6), $C(a6)).
 * Args: 4(SP) x/dst, 8(SP) x, 0xC(SP) y word, 0xE(SP) format, 0x12(SP) args. */
static void Sub_174478(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;                           /* 0x174478 link.w a6,#$ffc0 */
    uint32_t buf = a6 - 0x40u;                       /* the local buffer at -$40(a6) */

    wr32(m, a6, r->a[6]);                            /* the link saves A6 at (A6) */

    /* 0x17447C..0x174488: vsprintf(buf, 0xE(a6), 0x12(a6)) */
    push_long(m, r, rd32(m, a6 + 0x12u));
    push_long(m, r, rd32(m, a6 + 0x0Eu));
    push_long(m, r, buf);
    push_long(m, r, 0x017448Eu);
    Ea_006FB4(m, r);

    /* 0x17448E..0x17449A: draw(buf, 8(a6), 0xC(a6)) */
    push_word(m, r, rd16(m, a6 + 0x0Cu));
    push_long(m, r, rd32(m, a6 + 0x08u));
    push_long(m, r, buf);
    push_long(m, r, 0x01744A0u);
    Ea_0069F4(m, r);

    r->a[7] = sp + 4u;                               /* 0x1744A0 lea/unlk/rts */
    r->a[6] = rd32(m, a6);                           /* unlk a6 */
}

int Ea_173E34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = r->a[3];
    uint32_t d0, d2 = r->d[2], d4 = r->d[4], a0, a2;
    uint16_t field;

    /* 0x173E34..0x173E4C: push the 0x172602 args (flags, value, min, max, step) */
    push_word(m, r, 0x0001u);                        /* 0x173E34 move.w #$1,-(a7) */
    push_word(m, r, 0x000Fu);                        /* 0x173E38 move.w #$f,-(a7) */
    push_word(m, r, 0x0000u);                        /* 0x173E3C clr.w -(a7) */
    field = (uint16_t)((rd16(m, a4 + 0x14u) >> 12) & 0x000Fu); /* 0x173E3E bfextu {0:4} */
    push_word(m, r, field);                          /* 0x173E44 move.w d0,-(a7) */
    a0 = r->d[7];                                    /* 0x173E46 movea.l d7,a0 */
    d0 = rd8(m, a0);                                 /* 0x173E48/0x173E4A move.b (a0),d0 */
    push_word(m, r, (uint16_t)d0);                   /* 0x173E4C move.w d0,-(a7) */
    push_long(m, r, 0x017352u);                      /* 0x173E4E jsr $172602 */
    Ea_172602(m, r);
    d0 = r->d[0];
    r->a[7] += 10u;                                  /* 0x173E52 lea.l $a(a7),a7 */
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;   /* 0x173E56 ext.l d0 */
    r->d[0] = d0;
    /* 0x173E58 bfins d0,$14(a4){0:4}: the field starts at bit 15 of the word */
    wr16(m, a4 + 0x14u,
         (uint16_t)((rd16(m, a4 + 0x14u) & 0x0FFFu) | ((uint16_t)(d0 & 0x000Fu) << 12)));

    /* 0x173E5E..0x173E6C: stamp "ROUND 1:" into D4+0x592 through A3 */
    push_word(m, r, (uint16_t)d2);                   /* 0x173E5E move.w d2,-(a7) */
    a0 = d4;                                         /* 0x173E60 movea.l d4,a0 */
    push_long(m, r, a0 + 0x592u);                    /* 0x173E62 pea.l $592(a0) */
    push_long(m, r, 0x00174CB1u);                    /* 0x173E66 pea.l $174cb1.l */
    push_long(m, r, 0x01736Eu);                      /* 0x173E6C jsr (a3) */
    if (a3 == 0x00174478u)
        Sub_174478(m, r);
    else
        return -1;                                   /* a target we do not have */
    a2 = r->d[0];                                    /* 0x173E6E movea.l d0,a2 */

    /* 0x173E70..0x173E80: append the two digit glyph words at A2 */
    push_word(m, r, (uint16_t)d2);                   /* 0x173E70 move.w d2,-(a7) */
    push_long(m, r, 0x00000002u);                    /* 0x173E72 pea.l $2.w */
    field = (uint16_t)((rd16(m, a4 + 0x14u) >> 12) & 0x000Fu); /* 0x173E76 bfextu {0:4} */
    push_long(m, r, field);                          /* 0x173E7C move.l d0,-(a7) */
    push_long(m, r, a2);                             /* 0x173E7E move.l a2,-(a7) */
    push_long(m, r, 0x017384u);                      /* 0x173E80 jsr $172698 */
    Sub_172698(m, r);
    a2 = r->d[0];                                    /* 0x173E84 movea.l d0,a2 */

    /* 0x173E86: the ABORT capture stops here (F3_EXIT=173E86), after the
     * 0x172698 call and before the final 0x174478 draw. The draw cannot be
     * captured: the case body passes the 4-bit field value (0..0xF) as the
     * vararg pointer at 0x12(a6), so 0x174478's vsprintf reads a long at a
     * vector-table address, which MAME and the harness ROM image disagree on
     * (MAME returns 0 there, the model returns the ROM's initial SSP), and the
     * drawn length lands in D0/A0. */
    a2 = r->d[0];                                    /* 0x173E84 movea.l d0,a2 */
    return 0;
}
