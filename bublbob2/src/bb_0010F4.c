/* ROM 0x0010F4: fill 224 words at *(A5-0x3288) by cycling through the 8-word
 * pattern at 0x001138 + (*(A5-0x3290) << 4). */
#include "bb_auto.h"

int Bb_0010F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t sv_d7 = r->d[7];
    uint32_t a0, a1;
    uint16_t d7w, d4w;
    uint32_t d0 = 0u;
    int i;

    wr32(m, sp - 4u, sv_d7);                    /* 0x0010F4 movem.l d7, -(a7) */
    r->a[7] = sp - 4u;

    a0 = rd32(m, a5 - 0x3288u);                 /* 0x0010F8 movea.l -$3288(a5), a0 */
    d7w = rd16(m, a5 - 0x3290u);                /* 0x0010FC move.w -$3290(a5), d7 */
    d7w = (uint16_t)(d7w << 4);                 /* 0x001100 lsl.w #$4, d7 */
    a1 = 0x00001138u + (uint32_t)(int32_t)(int16_t)d7w; /* 0x001102 lea.l $34(PC, d7.w), a1 */

    r->d[6] = 0u;                               /* 0x001108 moveq #$0, d6 */
    d4w = 0x00DFu;                              /* 0x00110A move.w #$df, d4 */
    d0 = 0u;                                    /* 0x00110E moveq #$0, d0 */

    for (i = 0; i < 0xE0; i++) {                /* 0x001110..0x00111E dbra d4, $1110 */
        int16_t idx = (int16_t)(uint16_t)d0;
        uint16_t w = rd16(m, a1 + (uint32_t)((int32_t)idx * 2));
        uint16_t q, rem;

        wr16(m, a0, w);                         /* 0x001110 move.w (a1, d0.w * 2), (a0)+ */
        a0 += 2u;

        d0 = (uint32_t)(int32_t)(int16_t)((uint16_t)d0 + 1u); /* 0x001114..0x001116 addq.w #1, d0 ; ext.l d0 */
        q = (uint16_t)(d0 / 8u);                /* 0x001118 divu.w #$8, d0 */
        rem = (uint16_t)(d0 % 8u);
        d0 = ((uint32_t)q << 16) | (uint32_t)rem; /* 0x00111C swap d0 */
    }
    (void)d4w;

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = d0;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | 0xFFFFu;

    r->d[7] = rd32(m, r->a[7]);                 /* 0x001122 movem.l (a7)+, d7 */
    r->a[7] = sp + 4u;                          /* 0x001126 rts */
    return 0;
}
