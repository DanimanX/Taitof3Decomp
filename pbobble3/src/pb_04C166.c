/* ROM 0x04C166: fill tilemap words [start..end] (SP+4, SP+6) in 0x626200 + A5[-0x626] with 4-nibble packed value computed from 0xF - args (SP+8..SP+14). */
#include "pb_auto.h"

int Pb_04C166(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6;
    uint32_t save_sp;
    uint32_t a0;
    uint16_t d0, d1, d2, d3, d6, d7;

    push_long(m, r, r->a[6]);                      /* 0x04C166 link.w a6, #$0 */
    a6 = r->a[7];
    r->a[6] = a6;

    save_sp = a6 - 32u;                             /* 0x04C16A movem.l d0-d4/d6-d7/a0, -(a7) */
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[6]);
    wr32(m, save_sp + 24u, r->d[7]);
    wr32(m, save_sp + 28u, r->a[0]);

    d0 = (uint16_t)(0x000Fu - rd16(m, a6 + 12u));   /* 0x04C16E..0x04C178 */
    d1 = (uint16_t)(0x000Fu - rd16(m, a6 + 14u));   /* 0x04C172..0x04C17C */
    d2 = (uint16_t)(0x000Fu - rd16(m, a6 + 16u));   /* 0x04C174..0x04C180 */
    d3 = (uint16_t)(0x000Fu - rd16(m, a6 + 18u));   /* 0x04C176..0x04C184 */
    d6 = rd16(m, a6 + 8u);                          /* 0x04C188 move.w $8(a6), d6 */
    d7 = rd16(m, a6 + 10u);                         /* 0x04C18C move.w $a(a6), d7 */

    d1 = (uint16_t)((d1 & 0xFF0Fu) | ((d3 & 0xFu) << 4));  /* 0x04C190 bfins d3, d1{24:4} */
    d1 = (uint16_t)((d1 & 0xF0FFu) | ((d0 & 0xFu) << 8));  /* 0x04C194 bfins d0, d1{20:4} */
    d1 = (uint16_t)((d1 & 0x0FFFu) | ((d2 & 0xFu) << 12)); /* 0x04C198 bfins d2, d1{16:4} */

    a0 = 0x00626200u;                               /* 0x04C19C movea.l #$626200, a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u); /* 0x04C1A2 adda.w -$626(a5), a0 */
    a0 += (uint32_t)((int32_t)(int16_t)d6 * 2);     /* 0x04C1A6 lea.l (a0, d6.w * 2), a0 */
    d7 = (uint16_t)(d7 - d6);                       /* 0x04C1AA sub.w d6, d7 */

    do {                                            /* 0x04C1AC..0x04C1AE */
        wr16(m, a0, d1);                            /* 0x04C1AC move.w d1, (a0)+ */
        a0 += 2u;
    } while (d7-- != 0u);                           /* 0x04C1AE dbra d7, $4c1ac */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04C1B2 movem.l (a7)+, d0-d4/d6-d7/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[6] = rd32(m, save_sp + 20u);
    r->d[7] = rd32(m, save_sp + 24u);
    r->a[0] = rd32(m, save_sp + 28u);
    r->a[7] = a6;                                   /* 0x04C1B6 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x04C1B8 rts */
    return 0;
}
