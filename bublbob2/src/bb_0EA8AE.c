/* ROM 0x0EA8AE: redraw the "sound level" debug field of one sound channel.
 * Push D7, measure the current object pair (0x0EC830), hand (D0.w+0xD) and
 * D1.w to Line-A 0xA00D (text-cursor setter, 0x0EE83C), then print the
 * selected sound's channel level on that row: "--" when the sound command type
 * at A5[-0x7E82] is >= 2, else "%2.2x" of A5[-0x7E80 + D7.w*2].
 *
 *   0EA8AE move.l D7,-(a7) ; 0EA8B0 bsr 0EC830 ; 0EA8B4 addi.w #$D,D0
 *   0EA8B8 move.w D0,-(a7) ; 0EA8BA move.w D1,-(a7) ; 0EA8BC dc.w $A00D
 *   0EA8C0 addq.l #4,a7 ; 0EA8C2 move.l (a7)+,D7
 *   0EA8C4 D0 = word(A5-0x7E82) ; A0 = ((long *)(A5-0x7348))[D0.w]
 *   0EA8D0 cmpi.b #2,(A0) ; blt 0EA8E2
 *   0EA8D6 pea $ea988 ("--") ; 0EA8DA dc.w $A00E ; 0EA8DE addq.l #4,a7 ; rts
 *   0EA8E2 (no capture reaches it, not counted) "%2.2x" branch */
/* Fixed: SP - the final rts at 0x0EA8E0/0x0EA8F4 was missing its +4 pop of the return address. */
#include "bb_auto.h"

/* ROM 0x0EE83C: Line-A 0xA00D handler. It turns the two words the caller
 * pushed below the trap frame (D1.w and D0.w) into the text cursor at
 * A5-0x78A8: 0x61C000 + (D0.w & 0x3F) * 2 + (D1.w & 0x3F) << 7. */
static void h_a00d(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d1 = rd16(m, r->a[7]);            /* 0x0EE83E move.w $c(a6),d1 */
    uint32_t d0 = rd16(m, r->a[7] + 2u);       /* 0x0EE842 move.w $e(a6),d0 */
    uint32_t a0;

    d1 &= 0x3Fu;                               /* 0x0EE854 andi.w #$3f,d1 */
    d0 &= 0x3Fu;                               /* 0x0EE858 andi.w #$3f,d0 */
    a0 = 0x0061C000u + d0 * 2u;                /* 0x0EE84E / 0x0EE85C */
    d1 = (d1 << 7) & 0xFFFFu;                  /* 0x0EE860 lsl.w #$7,d1 */
    a0 = (a0 + (uint32_t)(int32_t)(int16_t)d1) & 0xFFFFFFu; /* 0x0EE862 adda.w */
    wr32(m, a5 - 0x78A8u, a0);                 /* 0x0EE864 */
}

/* ROM 0x0EE478: Line-A 0xA00E handler -- tiny printf into the text cursor at
 * A5-0x78A8. The format is the long at the caller's SP; the conversion value
 * follows at SP+4. Only the literals and the "%<w>.<p>x" conversion are
 * modelled (the only formats this routine is given are "--" and "%2.2x"). */
static void h_a00e(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint8_t attr = rd8(m, a5 - 0x789Eu); /* 0x0EE4BC move.b -$789e(a5),d0 */
    uint32_t fmt = rd32(m, r->a[7]);           /* 0x0EE482 movea.l $c(a4),a0 */
    uint32_t a2 = rd32(m, a5 - 0x78A8u);       /* 0x0EE48A movea.l -$78a8(a5),a2 */
    uint8_t c;

    while ((c = rd8(m, fmt)) != 0u) {          /* 0x0EE4A4 move.b (a0)+,d0 */
        fmt++;
        if (c == 0x25u) {                      /* 0x0EE4A8 cmpi.b #$25,d0 */
            uint32_t arg = rd32(m, r->a[7] + 4u);
            uint32_t prec = 0u;
            unsigned n = 0;
            uint8_t digits[8];

            while (rd8(m, fmt) >= 0x30u && rd8(m, fmt) <= 0x39u) /* width */
                fmt++;
            if (rd8(m, fmt) == 0x2Eu) {        /* 0x0EE4DE cmpi.b #$2e,d0 */
                fmt++;
                while (rd8(m, fmt) >= 0x30u && rd8(m, fmt) <= 0x39u) {
                    prec = prec * 10u + (uint32_t)(rd8(m, fmt) - 0x30u);
                    fmt++;
                }
            }
            if (rd8(m, fmt) == 0x78u) {        /* 0x0EE4EE cmpi.b #$78,d0 */
                do {
                    digits[n++] = (uint8_t)"0123456789abcdef"[arg & 0xFu];
                    arg >>= 4;
                } while (arg != 0u);
                while ((uint32_t)n < (prec != 0u ? prec : 1u))
                    digits[n++] = 0x30u;
            }
            fmt++;
            while (n > 0u) {
                wr16(m, a2, (uint16_t)((uint32_t)attr << 8 | digits[--n]));
                a2 += 2u;
            }
        } else {                               /* 0x0EE4B6..0x0EE4C2 move.w d0,(a2)+ */
            wr16(m, a2, (uint16_t)((uint32_t)attr << 8 | c));
            a2 += 2u;
        }
    }
    wr32(m, a5 - 0x78A8u, a2);                 /* 0x0EE498 move.l a2,-$78a8(a5) */
}

int Bb_0EA8AE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    push_long(m, r, r->d[7]);                  /* 0x0EA8AE move.l d7,-(a7) */
    push_long(m, r, 0x000EA8B4u);              /* 0x0EA8B0 bsr.w $ec830 */
    (void)Bb_0EC830(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u)
        | (uint16_t)((r->d[0] & 0xFFFFu) + 0x0Du); /* 0x0EA8B4 addi.w #$d,d0 */
    push_word(m, r, (uint16_t)r->d[0]);        /* 0x0EA8B8 move.w d0,-(a7) */
    push_word(m, r, (uint16_t)r->d[1]);        /* 0x0EA8BA move.w d1,-(a7) */
    h_a00d(m, r);                              /* 0x0EA8BC dc.w $a00d */
    r->a[7] += 4u;                             /* 0x0EA8C0 addq.l #4,a7 */
    r->d[7] = rd32(m, r->a[7]);                /* 0x0EA8C2 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x7E82u); /* 0x0EA8C4 */
    r->a[0] = rd32(m, a5 - 0x7348u);           /* 0x0EA8C8 movea.l -$7348(a5),a0 */
    r->a[0] = rd32(m, r->a[0]
                   + (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 4)); /* 0x0EA8CC */
    if ((int8_t)rd8(m, r->a[0]) >= 2) {        /* 0x0EA8D0 cmpi.b #$2,(a0) ; blt */
        push_long(m, r, 0x000EA988u);          /* 0x0EA8D6 pea.l $ea988(pc) ("--") */
        h_a00e(m, r);                          /* 0x0EA8DA dc.w $a00e */
        r->a[7] += 4u;                         /* 0x0EA8DE addq.l #4,a7 */
    } else {
        /* 0x0EA8E2 (no capture reaches it, not counted) */
        r->d[6] = (r->d[6] & 0xFFFF0000u)
            | rd16(m, a5 - 0x7E80u + (uint32_t)(uint16_t)r->d[7] * 2u);
        push_long(m, r, r->d[6]);              /* 0x0EA8E8 move.l d6,-(a7) */
        push_long(m, r, 0x000EA982u);          /* 0x0EA8EA pea.l $ea982(pc) ("%2.2x") */
        h_a00e(m, r);                          /* 0x0EA8EE dc.w $a00e */
        r->a[7] += 8u;                         /* 0x0EA8F2 addq.l #8,a7 */
    }
    r->a[7] += 4u;                             /* 0x0EA8E0 / 0x0EA8F4 rts */
    return 0;
}
