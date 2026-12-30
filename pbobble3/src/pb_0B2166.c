/* ROM 0x0B2166: allocate and initialize a particle/effect slot at *0x41F768 from A1. */
#include "pb_auto.h"

int Pb_0B2166(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = rd32(m, 0x0041F768u);              /* 0x0B2166 movea.l $41f768.l, a2 */

    wr8(m, a2 + 0u, 0x80u);                         /* 0x0B216C move.b #$80, (a2) */
    wr8(m, a2 + 1u, 0u);                            /* 0x0B2170 clr.b $1(a2) */
    wr8(m, a2 + 2u, (uint8_t)r->d[4]);              /* 0x0B2174 move.b d4, $2(a2) */
    wr8(m, a2 + 3u, 0u);                            /* 0x0B2178 clr.b $3(a2) */
    wr32(m, a2 + 4u, 0u);                           /* 0x0B217C clr.l $4(a2) */
    wr32(m, a2 + 8u, 0u);                           /* 0x0B2180 clr.l $8(a2) */
    wr8(m, a2 + 6u, 0u);                            /* 0x0B2184 clr.b $6(a2) */
    wr8(m, a2 + 7u, 0u);                            /* 0x0B2188 clr.b $7(a2) */
    wr16(m, a2 + 12u, rd16(m, a1 + 12u));           /* 0x0B218C move.w $c(a1), $c(a2) */
    wr16(m, a2 + 14u, rd16(m, a1 + 14u));           /* 0x0B2192 move.w $e(a1), $e(a2) */
    wr8(m, a2 + 4u, 0u);                            /* 0x0B2198 clr.b $4(a2) */
    wr8(m, a2 + 5u, 0u);                            /* 0x0B219C clr.b $5(a2) */

    /* 0x0B21A0 bra.b $b2152 (tail into ROM 0x0B2152) */
    wr16(m, 0x0041F7B2u, (uint16_t)(rd16(m, 0x0041F7B2u) + 1u)); /* 0x0B2152 addi.w #$1, $41f7b2.l */
    wr32(m, 0x0041F768u, rd32(m, 0x0041F768u) + 0x10u);          /* 0x0B215A addi.l #$10, $41f768.l */

    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x0B2164 rts */
    return 0;
}
