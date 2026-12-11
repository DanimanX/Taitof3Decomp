/* ROM 0x00A800: mid-table entry: burn D0 through seven MOVEP.L stores to
 * A6+0x1CE (0x1A3C), then read one byte pair out of the tile data pointer
 * A0: A0 += (D3.w << 6) + 2*((D3.w << 6) + D2.w), D0.b = *A0++,
 * D1.w = *A0, then rts. */
#include "gl_auto.h"

int Gl_00A800(const f3mem_t *m, f3regs_t *r)
{
    uint32_t base = r->a[6] + 0x1CEu;
    uint32_t d2 = r->d[2], d3 = r->d[3], a0 = r->a[0];
    int i;

    for (i = 0; i < 7; i++) {                         /* 0x00A800..0x00A818 movep.l */
        wr8(m, base + 0u, (uint8_t)(r->d[0] >> 24));
        wr8(m, base + 2u, (uint8_t)(r->d[0] >> 16));
        wr8(m, base + 4u, (uint8_t)(r->d[0] >> 8));
        wr8(m, base + 6u, (uint8_t)(r->d[0]));
    }

    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((d3 & 0xFFFFu) << 6); /* 0x00A81C lsl.w #$6,d3 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) + (d3 & 0xFFFFu)); /* 0x00A81E add.w d3,d2 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)(2u * (d2 & 0xFFFFu)); /* 0x00A820 add.w d2,d2 */
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)d2;  /* 0x00A822 adda.w d2,a0 */
    r->d[3] = d3;
    r->d[2] = d2;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0);   /* 0x00A824 move.b (a0)+,d0 */
    a0 += 1u;
    r->d[1] = rd8(m, a0);                             /* 0x00A826 moveq #$0,d1 ; 0x00A828 move.b (a0),d1 */
    r->a[0] = a0;
    r->a[7] += 4u;                                    /* 0x00A82A rts */
    return 0;
}
