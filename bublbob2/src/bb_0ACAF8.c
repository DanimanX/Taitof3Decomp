/* ROM 0x0ACAF8: per-frame piece of an item/enemy state handler: cycle the
 * palette of the 4-frame animation table (0x0AF6C6) every 4th frame, count the
 * byte A4+0x26 down (on underflow play sound 0x7D), then either drop the record
 * (bit 7 of A4+2 set: zero the long at A4) or hand A4 to 0x0431AE. */
#include "bb_auto.h"

/* ROM 0x0EA2BC: enter Line-A service "opcode": build the exception frame the
 * dispatcher sees (SR, return PC, format word, link A6) and its D0/A0 save
 * area, then call the handler with D0 = opcode & 0x7F. -1 if untranslated. */
static int la_call(const f3mem_t *m, f3regs_t *r, uint16_t opcode,
                   int (*fn)(const f3mem_t *, f3regs_t *))
{
    uint32_t y = r->a[7], frame, sv_a6 = r->a[6];

    r->a[7] -= 8u;                             /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, (uint16_t)(r->sr | 0x2000u));
    wr32(m, r->a[7] + 2u, 0x0000AF6BEu);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                    /* link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = (uint16_t)(opcode & 0x7Fu);      /* 0x0EA2D0 andi.w #$7f */
    push_long(m, r, 0x0000EA2DAu);             /* 0x0EA2D4 jsr ([table,d0.w*4]) */
    if (fn(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);             /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = y;
    return 0;
}

/* ROM 0x0AF680: every 4th global frame (A5-0x7FFE & 3 == 0) step A5+0x6CDF
 * through 0..3 and queue one palette DMA (Line-A 0xA01F) of the 4-word block
 * 0x4461E0 from the source pointer 0x0AF6C6[n]. A1 is left on that pointer. */
static int sAF680(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t n;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, a5 - 0x7FFEu) & 3u); /* 0x0AF680 */
    if ((uint16_t)r->d[0] != 0u) {             /* 0x0AF688 bne 0x0AF6C4 */
        r->a[7] += 4u;                         /* 0x0AF6C4 rts */
        return 0;
    }
    n = (uint8_t)(rd8(m, a5 + 0x6CDFu) + 1u);  /* 0x0AF68A addq.b #1,$6cdf(a5) */
    wr8(m, a5 + 0x6CDFu, n);
    if ((int8_t)n > 3)                         /* 0x0AF68E cmpi.b #$3 ; ble 0x0AF69A */
        wr8(m, a5 + 0x6CDFu, 0u);              /* 0x0AF696 clr.b $6cdf(a5) */
    n = rd8(m, a5 + 0x6CDFu);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | n;     /* 0x0AF69A move.b $6cdf(a5),d0 */
    r->a[1] = rd32(m, 0x0000AF6C6u + (uint32_t)n * 4u); /* 0x0AF69E movea.l $af6c6(pc,d0.w),a1 */

    push_long(m, r, r->a[1]);                  /* 0x0AF6A4 pea.l (a1) */
    push_long(m, r, 0x004461E0u);              /* 0x0AF6A6 move.l #$4461e0,-(a7) */
    push_word(m, r, 4u);                       /* 0x0AF6AC */
    push_word(m, r, 4u);                       /* 0x0AF6B0 */
    push_word(m, r, 4u);                       /* 0x0AF6B4 */
    push_word(m, r, 4u);                       /* 0x0AF6B8 */
    if (la_call(m, r, 0xA01Fu, Bb_0ED85C) < 0) /* 0x0AF6BC dc.w $a01f */
        return -1;
    r->a[7] += 0x10u;                          /* 0x0AF6C0 lea.l $10(a7),a7 */
    r->a[7] += 4u;                             /* 0x0AF6C4 rts */
    return 0;
}

int Bb_0ACAF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t v;

    push_long(m, r, 0x0000ACAFCu);             /* 0x0ACAF8 bsr.w $af680 */
    if (sAF680(m, r) < 0)
        return -1;

    v = (uint8_t)(rd8(m, a4 + 0x26u) - 1u);    /* 0x0ACAFC subq.b #1,$26(a4) */
    wr8(m, a4 + 0x26u, v);
    if (v == 0xFFu) {                          /* 0x0ACB00 bcc 0x0ACB0E (borrow) */
        push_word(m, r, 0x7Du);                /* 0x0ACB02 move.w #$7d,-(a7) */
        push_long(m, r, 0x0000ACB0Cu);         /* 0x0ACB06 jsr $f44b6.l */
        if (Bb_0F44B6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                         /* 0x0ACB0C addq.l #$2,a7 */
    }

    if ((rd8(m, a4 + 0x02u) & 0x80u) != 0u) {  /* 0x0ACB0E btst.b #7,$2(a4) ; beq */
        wr32(m, a4, 0u);                       /* 0x0ACB16 clr.l (a4) */
        r->a[7] += 4u;                         /* 0x0ACB18 rts */
        return 0;
    }

    push_long(m, r, a4);                       /* 0x0ACB1A pea.l (a4) */
    push_long(m, r, 0x0000ACB22u);             /* 0x0ACB1C jsr $431ae.l */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0ACB22 lea.l $4(a7),a7 */
    r->a[7] += 4u;                             /* 0x0ACB26 rts */
    return 0;
}
