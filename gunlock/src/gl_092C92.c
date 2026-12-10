/* ROM 0x092C92: shift a 31-entry 8-byte block and store two screen deltas. */
#include "gl_auto.h"

int Gl_092C92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a2, a3;
    uint32_t d0, d1;
    uint16_t d7;
    int i;

    wr32(m, a4 + 0x28u, rd32(m, a4 + 0x08u));      /* 0x092C92 */
    wr32(m, a4 + 0x2Cu, rd32(m, a4 + 0x0Cu));      /* 0x092C98 */

    d0 = rd32(m, a4 + 0x18u);                      /* 0x092C9E */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0); /* 0x092CA2 */
    d0 = rd32(m, a4 + 0x1Cu);                      /* 0x092CA6 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0); /* 0x092CAA */

    wr16(m, a4 + 0x44u, 0u);                       /* 0x092CAE */

    a3 = a4 + 0x80u;                               /* 0x092CB4 */
    d0 = rd32(m, a4 + 0x28u);                      /* 0x092CB8 */
    d0 -= rd32(m, a4 + 0x08u);                     /* 0x092CBC */
    wr16(m, a3 + 0u, (uint16_t)d0);                /* 0x092CC0 */
    d0 = rd32(m, a4 + 0x2Cu);                      /* 0x092CC2 */
    d0 -= rd32(m, a4 + 0x0Cu);                     /* 0x092CC6 */
    wr16(m, a3 + 2u, (uint16_t)d0);                /* 0x092CCA */

    a3 = a4 + 0x178u;                              /* 0x092CCE */
    a2 = a3;                                       /* 0x092CD2 */
    a2 -= 8u;                                      /* 0x092CD4 */
    d7 = 0x1eu;                                    /* 0x092CD6 */

    /* 0x092CDA..0x092CE6: DBRA #30 runs this body 31 times. */
    for (i = 0; i < 31; i++) {
        wr32(m, a3 + 0u, rd32(m, a2 + 0u));        /* 0x092CDA */
        wr8(m, a3 + 7u, rd8(m, a2 + 7u));          /* 0x092CDC */
        a3 = a2;                                   /* 0x092CE2 */
        a2 -= 8u;                                  /* 0x092CE4 */
        d7--;                                      /* 0x092CE6 dbra d7 */
    }

    wr16(m, a3 + 0u, 0u);                          /* 0x092CEA */
    wr16(m, a3 + 2u, 0u);                          /* 0x092CEE */
    wr8(m, a3 + 7u, rd8(m, a4 + 0x38u));           /* 0x092CF4 */

    d0 = rd32(m, a4 + 0x08u);                      /* 0x092CFA */
    d1 = rd32(m, a4 + 0x0Cu);                      /* 0x092CFE */
    d0 -= rd32(m, a5 - 0x2968u);                   /* 0x092D02 */
    d0 = (uint32_t)((int32_t)d0 >> 8);             /* 0x092D06 */
    d1 = (uint32_t)((int32_t)d1 >> 8);             /* 0x092D08 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 - 8u); /* 0x092D0A subq.w #8 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 - 8u); /* 0x092D0C subq.w #8 */
    wr16(m, a4 + 0x24u, (uint16_t)d0);             /* 0x092D0E */
    wr16(m, a4 + 0x26u, (uint16_t)d1);             /* 0x092D12 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[7] = d7;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] = r->a[7] + 4u;                        /* 0x092D16 rts */
    return 0;
}
