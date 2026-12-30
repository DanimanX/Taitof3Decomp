/* ROM 0x04C1BA: set bits 10..8 (palette/attr 3-bit field at SP+8) across tilemap words [start..end] (SP+4, SP+6) in 0x626000 + A5[-0x626]. */
#include "pb_auto.h"

int Pb_04C1BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6;
    uint32_t save_sp;
    uint32_t a0;
    uint16_t d0, d6, d7, d1;

    push_long(m, r, r->a[6]);                      /* 0x04C1BA link.w a6, #$0 */
    a6 = r->a[7];
    r->a[6] = a6;

    save_sp = a6 - 20u;                             /* 0x04C1BE movem.l d0-d1/d6-d7/a0, -(a7) */
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[6]);
    wr32(m, save_sp + 12u, r->d[7]);
    wr32(m, save_sp + 16u, r->a[0]);

    d0 = rd16(m, a6 + 12u);                         /* 0x04C1C2 move.w $c(a6), d0 */
    d6 = rd16(m, a6 + 8u);                          /* 0x04C1C6 move.w $8(a6), d6 */
    d7 = rd16(m, a6 + 10u);                         /* 0x04C1CA move.w $a(a6), d7 */

    a0 = 0x00626000u;                               /* 0x04C1CE movea.l #$626000, a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u); /* 0x04C1D4 adda.w -$626(a5), a0 */
    a0 += (uint32_t)((int32_t)(int16_t)d6 * 2);     /* 0x04C1D8 lea.l (a0, d6.w * 2), a0 */
    d7 = (uint16_t)(d7 - d6);                       /* 0x04C1DC sub.w d6, d7 */

    do {                                            /* 0x04C1DE..0x04C1E6 */
        d1 = rd16(m, a0);                           /* 0x04C1DE move.w (a0), d1 */
        d1 = (uint16_t)((d1 & 0xF8FFu) | ((d0 & 7u) << 8)); /* 0x04C1E0 bfins d0, d1{21:3} */
        wr16(m, a0, d1);                            /* 0x04C1E4 move.w d1, (a0)+ */
        a0 += 2u;
    } while (d7-- != 0u);                           /* 0x04C1E6 dbra d7, $4c1de */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04C1EA movem.l (a7)+, d0-d1/d6-d7/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[6] = rd32(m, save_sp + 8u);
    r->d[7] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[7] = a6;                                   /* 0x04C1EE unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x04C1F0 rts */
    return 0;
}
