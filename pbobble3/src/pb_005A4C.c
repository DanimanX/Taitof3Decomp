/* ROM 0x005A4C: copy arg2*8 longs from arg0 to 0x61E000 + (arg1 << 5). */
#include "pb_auto.h"

int Pb_005A4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 16u;
    uint32_t a0, a1;
    uint16_t d0w, d7w;

    wr32(m, a6_frame, r->a[6]);                     /* 0x005A4C link.w a6, #$0 */

    wr32(m, save_sp + 0u, r->d[0]);                 /* 0x005A50 movem.l d0/d7/a0-a1, -(a7) */
    wr32(m, save_sp + 4u, r->d[7]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    a0 = rd32(m, a6_frame + 8u);                    /* 0x005A54 movea.l $8(a6), a0 */
    d0w = (uint16_t)(rd16(m, a6_frame + 12u) << 5); /* 0x005A5E..0x005A62 move.w $c(a6), d0 ; lsl.w #5, d0 */
    a1 = 0x0061E000u + (uint32_t)(int32_t)(int16_t)d0w; /* 0x005A58,0x005A64 lea.l $61e000.l, a1 ; adda.w d0, a1 */
    d7w = (uint16_t)((uint16_t)(rd16(m, a6_frame + 14u) << 3) - 1u); /* 0x005A66..0x005A6C */

    do {                                            /* 0x005A6E..0x005A70 */
        wr32(m, a1, rd32(m, a0));                   /* 0x005A6E move.l (a0)+, (a1)+ */
        a0 += 4u;
        a1 += 4u;
    } while (d7w-- != 0u);                          /* 0x005A70 dbra d7, $5a6e */

    /* 0x005A74 movem.l (a7)+, d0/d7/a0-a1 */
    /* 0x005A78 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x005A7A rts */
    return 0;
}
