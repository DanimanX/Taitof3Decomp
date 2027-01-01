/* ROM 0x002E32: write 8-byte palette transfer entry at 0x4130C0+D2.w, increment A5-0x2360, restore movem/unlk frame and return (tail of 0x002E0E). */
#include "pb_auto.h"

int Pb_002E32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a2;
    uint16_t d0w;
    uint32_t a6_frame;

    a2 = 0x004130C0u;                               /* 0x002E32 lea.l $4130c0.l, a2 */
    a2 += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[2]; /* 0x002E38 adda.w d2, a2 */
    d0w = (uint16_t)((uint16_t)r->d[0] << 6);       /* 0x002E3A lsl.w #$6, d0 */
    wr16(m, a2, (uint16_t)r->d[1]);                 /* 0x002E3C move.w d1, (a2) */
    wr32(m, a2 + 2u, r->a[0]);                      /* 0x002E3E move.l a0, $2(a2) */
    wr16(m, a2 + 6u, d0w);                          /* 0x002E42 move.w d0, $6(a2) */
    wr16(m, a5 - 0x235Eu, 2u);                      /* 0x002E46 move.w #$2, -$235e(a5) */
    wr16(m, a5 - 0x2360u, (uint16_t)(rd16(m, a5 - 0x2360u) + 1u)); /* 0x002E4C addq.w #$1, -$2360(a5) */

    r->d[0] = rd32(m, sp + 0u);                     /* 0x002E50 movem.l (a7)+, d0-d2/a0/a2 */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->a[0] = rd32(m, sp + 12u);
    r->a[2] = rd32(m, sp + 16u);

    a6_frame = r->a[6];                             /* 0x002E54 unlk a6 */
    r->a[6] = rd32(m, a6_frame);
    r->sr &= 0xF0FFu;                               /* 0x002E56 andi.w #$f0ff, sr */
    r->a[7] = a6_frame + 8u;                        /* 0x002E54..0x002E5A unlk + rts */
    return 0;
}
