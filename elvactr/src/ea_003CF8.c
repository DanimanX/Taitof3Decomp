/* ROM 0x003CF8: pull three words off the A3 script stream into the object
 * fields at A4+0x7A, +0x7C, +0x7E, then store the advanced A3 read position
 * at A4+0x1C and return.
 *
 *   003CF8  move.w (A3)+,0x7A(A4)
 *   003CFC  move.w (A3)+,0x7C(A4)
 *   003D00  move.w (A3)+,0x7E(A4)
 *   003D04  bra.w 0x3DBE            ; shared tail, not the 0x3D08 pair
 *   003DBE  move.l A3,0x1C(A4)
 *   003DC2  rts
 *
 * Only A3 (entry + 6), SP (rts) and the four A4 fields change. */
#include "ea_auto.h"

int Ea_003CF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint16_t w;

    w = rd16(m, a3);                               /* 0x003CF8 move.w (A3)+ */
    a3 += 2u;
    wr16(m, a4 + 0x007Au, w);

    w = rd16(m, a3);                               /* 0x003CFC move.w (A3)+ */
    a3 += 2u;
    wr16(m, a4 + 0x007Cu, w);

    w = rd16(m, a3);                               /* 0x003D00 move.w (A3)+ */
    a3 += 2u;
    wr16(m, a4 + 0x007Eu, w);

    r->a[3] = a3;                                  /* 0x003D04 bra.w 0x3DBE */
    wr32(m, a4 + 0x001Cu, a3);                     /* 0x003DBE move.l A3,0x1C(A4) */
    r->a[7] = r->a[7] + 4u;                        /* 0x003DC2 rts */
    return 0;
}
