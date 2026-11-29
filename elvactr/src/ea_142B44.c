/* ROM 0x142B44: load a pointer from a ROM table indexed by D0, then copy a word from that table into A1+0x0C using A1+0x0A as a new index. */
#include "ea_auto.h"

int Ea_142B44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t a1 = r->a[1];
    uint32_t tbl;

    /* 0x142B44 move.w $4e(a0), d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)rd16(m, r->a[0] + 0x4Eu);

    /* 0x142B48 movea.l $142b5c(pc, d0.w), a2 */
    tbl = 0x142B5Cu + ((uint16_t)d0 << 2);
    r->a[2] = rd32(m, tbl);

    /* 0x142B4C nop */
    /* 0x142B4E nop */

    /* 0x142B50 move.w $a(a1), d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)rd16(m, a1 + 0x0Au);

    /* 0x142B54 move.w (a2, d0.w * 2), $c(a1) */
    wr16(m, a1 + 0x0Cu, (uint16_t)rd16(m, r->a[2] + ((uint16_t)d0 << 1)));

    /* 0x142B5A rts */
    r->d[0] = d0;
    r->a[7] = r->a[7] + 4u;
    return 0;
}
