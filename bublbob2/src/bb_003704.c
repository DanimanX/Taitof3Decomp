/* ROM 0x003704: initialize object slot at A5-0x6BB8 (0x401448) and set
 * A5+0xF6 = 1, A5+0xF8 = 1. Returns A6 pointing to the slot. */
#include "bb_auto.h"

int Bb_003704(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = a5 - 0x6BB8u;                /* 0x003704 lea -$6bb8(a5),a6 */

    r->a[6] = a6;
    wr32(m, a6 + 0x00u, 0u);                   /* 0x003708 move.l #0,(a6) */
    wr8(m, a6 + 0x00u, 0x8Cu);                 /* 0x00370E move.b #$8c,(a6) */
    wr16(m, a6 + 0x04u, 0x1178u);              /* 0x003712 move.w #$1178,4(a6) */
    wr16(m, a6 + 0x10u, 0u);                   /* 0x003718 move.w #0,$10(a6) */
    wr16(m, a6 + 0x12u, 0u);                   /* 0x00371E move.w #0,$12(a6) */
    wr16(m, a6 + 0x16u, 0u);                   /* 0x003724 move.w #0,$16(a6) */
    wr8(m, a6 + 0x0Eu, 0u);                    /* 0x00372A move.b #0,$e(a6) */
    wr16(m, a6 + 0x06u, 0x0040u);              /* 0x003730 move.w #$40,6(a6) */
    wr16(m, a6 + 0x0Au, 0x0040u);              /* 0x003736 move.w #$40,$a(a6) */
    wr16(m, a5 + 0x00F6u, 1u);                 /* 0x00373C move.w #1,$f6(a5) */
    wr16(m, a5 + 0x00F8u, 1u);                 /* 0x003742 move.w #1,$f8(a5) */
    r->a[7] += 4u;                             /* 0x003748 rts */
    return 0;
}
