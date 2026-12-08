/* ROM 0x028990: find a free 0x18-byte slot in the 24-entry table at
 * A5-0x2BA8 (0x405458, a negative word marks a free slot) and initialise it
 * as an effect/spawn record: type/counter words, three 12-bit fields rotated
 * out of D3 and offset by the base word at ROM 0xC71CE. Returns untouched
 * when no slot is free or D2's scaled value is out of range. */
#include "gl_auto.h"

static uint32_t rol_long(uint32_t v, unsigned n)
{
    n &= 31u;
    if (n == 0u) return v;
    return (v << n) | (v >> (32u - n));
}

int Gl_028990(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d7 = r->d[7];
    uint32_t a0 = r->a[0];
    uint16_t w;
    int i;

    r->a[7] = sp - 24u;                            /* 0x028990 movem.l d0-d3/d7/a0,-(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, d3);
    wr32(m, r->a[7] + 16u, d7);
    wr32(m, r->a[7] + 20u, a0);

    d7 = 0u;                                       /* 0x028994 moveq #0,d7 */
    a0 = a5 - 0x2BA8u;                             /* 0x028996 lea -0x2BA8(a5),a0 */
    d7 = (d7 & 0xFFFF0000u) | 0x0017u;             /* 0x02899A move.w #$17,d7 */
    for (;;) {                                     /* 0x02899E tst.w (a0) */
        w = rd16(m, a0);
        if ((w & 0x8000u) != 0u) break;            /* 0x0289A0 bmi */
        a0 += 0x18u;                               /* 0x0289A2 lea 0x18(a0),a0 */
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)((d7 & 0xFFFFu) - 1u);
        if ((d7 & 0xFFFFu) == 0xFFFFu) goto done;  /* 0x0289A6 dbra */
    }

    /* slot found - no capture reaches the block below yet */
    d2 = (uint32_t)((int32_t)d2 >> 8);             /* 0x0289B0 (no capture reaches it yet) */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) + 0x0100u);
    if ((d2 & 0xFFFFu) == 0u) goto done;           /* 0x0289B6 beq */
    if ((uint16_t)(d2 & 0xFFFFu) >= 0x0900u) goto done; /* 0x0289BC bcc */

    wr16(m, a0 + 0u, 0x0066u);                     /* 0x0289BE */
    wr32(m, a0 + 4u, d0);                          /* 0x0289C2 */
    wr32(m, a0 + 8u, d1);                          /* 0x0289C6 */
    wr16(m, a0 + 12u, d2 & 0xFFFFu);               /* 0x0289CA */
    d7 = (d7 << 16) | (d7 >> 16);                  /* 0x0289CE swap d7 */
    wr8(m, a0 + 2u, (uint8_t)(d7 & 0xFFu));        /* 0x0289D0 */
    if ((d7 & 0x80u) == 0u)                        /* 0x0289D4 bmi */
        wr16(m, a0 + 0u, 0x004Eu);                 /* 0x0289D6 */
    wr32(m, a0 + 14u, 0xFFF30000u);                /* 0x0289DA */
    wr8(m, a0 + 3u, 0u);                           /* 0x0289E2 */
    if ((d4 & 0x8000u) != 0u)                      /* 0x0289E8 tst.w d4 ; bpl */
        wr8(m, a0 + 3u, 0x1Au);                    /* 0x0289EC */
    d7 = 0u;                                       /* 0x0289F2 moveq #0,d7 */
    d1 = (d1 & 0xFFFF0000u) | 0x000Fu;             /* 0x0289F4 move.w #$f,d1 */
    d2 = (d2 & 0xFFFF0000u) | rd16(m, 0xC71CEu);   /* 0x0289F8 move.w $c71ce.l,d2 */
    if (rd8(m, a0 + 2u) != 0u)                     /* 0x0289FE tst.b 2(a0) ; beq */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) + 0x000Bu);

    d0 = 12u;                                      /* 0x028A08 moveq #$c,d0 */
    d3 = rol_long(d3, d0);                         /* 0x028A0A rol.l d0,d3 */
    for (i = 0; i < 3; i++) {
        d3 = rol_long(d3, 4u);                     /* 0x028A0C/0x028A20/0x028A34 rol.l #4,d3 */
        d0 = (d3 & 0xFFFFu) & (d1 & 0xFFFFu);      /* 0x028A0E move.w d3,d0 ; and.w d1,d0 */
        if (d0 != 0u || d7 != 0u) {                /* 0x028A12 bne ; 0x028A14 tst.w d7 */
            d0 = (uint16_t)(d0 + (d2 & 0xFFFFu));  /* 0x028A18 add.w d2,d0 */
            d7 = 1u;                               /* 0x028A1A moveq #1,d7 */
        }
        wr16(m, a0 + 0x12u + (uint32_t)i * 2u, d0 & 0xFFFFu);
    }

done:
    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x028A48 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[7] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;
    return 0;
}
