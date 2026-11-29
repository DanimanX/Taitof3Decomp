/* ROM 0x0A3174: clear a w-word by h-row block of sprite RAM starting at
 * 0x61C000 + 2*x + 128*y, where (x,y) is the word pair at *rect:
 *
 *   0A3174  movem.l {D0 D1 D2 D3 A0 A1},-(SP)
 *   0A3178  D2 = word SP+4 (w) ; D3 = word SP+6 (h) ; A0 = long SP+8 (rect)
 *   0A3184  D0 = rect[0] (x) ; D1 = rect[1] (y)
 *   0A3188  A0 = 0x61C000 ; add.w D0,D0 ; lsl.w #7,D1 ; adda.w D0,A0 ; adda.w D1,A0
 *   0A3196  w-- ; h-- ; A1 = A0 ; D0 = D2 ; do clr.w (A0)+ while (dbra D0)
 *   0A31A4  A0 = A1+0x80 ; dbra D3 -> back to 0x0A319A
 *   0A31AC  movem.l (SP)+,{D0 D1 D2 D3 A0 A1} ; rts
 *
 * Every register is restored; only sprite RAM words are zeroed. */
#include "ea_auto.h"

int Ea_0A3174(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint16_t w, h, n;

    r->a[7] = sp - 24u;                            /* 0x0A3174 movem.l */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, d3);
    wr32(m, r->a[7] + 16u, a0);
    wr32(m, r->a[7] + 20u, a1);

    w = rd16(m, sp + 4u);                          /* 0x0A3178 move.w $1c(SP),D2 */
    h = rd16(m, sp + 6u);                          /* 0x0A317C move.w $1e(SP),D3 */
    a0 = rd32(m, sp + 8u);                         /* 0x0A3180 movea.l $20(SP),A0 */

    d0 = (d0 & 0xFFFF0000u) | rd16(m, a0);         /* 0x0A3184 move.w (A0)+,D0 */
    a0 += 2u;
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a0);         /* 0x0A3186 move.w (A0)+,D1 */
    a0 += 2u;

    a0 = 0x61C000u;                                /* 0x0A3188 lea.l $61c000.l,A0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + d0); /* 0x0A318E add.w D0,D0 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 << 7); /* 0x0A3190 lsl.w #7,D1 */
    a0 += (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu); /* 0x0A3192 adda.w D0,A0 */
    a0 += (uint32_t)(int32_t)(int16_t)(d1 & 0xFFFFu); /* 0x0A3194 adda.w D1,A0 */

    d2 = (d2 & 0xFFFF0000u) | (uint16_t)(w - 1u);  /* 0x0A3196 subq.w #1,D2 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)(h - 1u);  /* 0x0A3198 subq.w #1,D3 */

    for (;;) {                                     /* 0x0A319A outer row loop */
        a1 = a0;                                   /* 0x0A319A movea.l A0,A1 */
        n  = (uint16_t)(d2 & 0xFFFFu);             /* 0x0A319C move.w D2,D0 */
        do {
            wr16(m, a0, 0u);                       /* 0x0A319E clr.w (A0)+ */
            a0 += 2u;
            n = (uint16_t)(n - 1u);                /* 0x0A31A0 dbra D0 */
        } while (n != 0xFFFFu);

        a0 = a1 + 0x80u;                           /* 0x0A31A4 lea.l $80(A1),A0 */
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((d3 & 0xFFFFu) - 1u); /* 0x0A31A8 dbra D3 */
        if ((uint16_t)(d3 & 0xFFFFu) == 0xFFFFu)
            break;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x0A31AC movem.l (SP)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[1] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;                             /* 0x0A31B0 rts pops caller PC */
    return 0;
}
