/* ROM 0x0A69FE: queue two 18-byte blit descriptors at the write cursor
 * A5+0x1D00 (walked downwards, one per entry) for the point (D0,D1) and for
 * (D0-16,D1-16) relative to the base at A5+0x1BC4/A5+0x1BC6, each guarded by
 * the countdown A5+0x1CF0. */
#include "ea_auto.h"

int Ea_0A69FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a1 = r->a[1];
    uint16_t d4, d5;

    r->a[7] = sp - 8u;                             /* 0A69FE movem.l d0-d1,-(a7) */
    wr32(m, sp - 8u, r->d[1]);
    wr32(m, sp - 4u, r->d[0]);

    d4 = (uint16_t)r->d[0];                        /* 0A6A02 move.w d0,d4 */
    d5 = (uint16_t)r->d[1];                        /* 0A6A04 move.w d1,d5 */
    d4 = (uint16_t)(d4 - rd16(m, a5 + 0x1BC4u));   /* 0A6A06 sub.w */
    d5 = (uint16_t)(d5 - rd16(m, a5 + 0x1BC6u));   /* 0A6A0A sub.w */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;

    if (rd16(m, a5 + 0x1CF0u) != 0) {              /* 0A6A0E tst.w / beq */
        a1 = rd32(m, a5 + 0x1D00u);                /* 0A6A14 movea.l */
        a1 -= 2u; wr16(m, a1, 0u);                 /* 0A6A18 */
        a1 -= 2u; wr16(m, a1, 0u);                 /* 0A6A1C */
        a1 -= 2u; wr16(m, a1, 2u);                 /* 0A6A20 */
        a1 -= 2u; wr16(m, a1, d5);                 /* 0A6A24 */
        a1 -= 2u; wr16(m, a1, d4);                 /* 0A6A26 */
        a1 -= 2u; wr16(m, a1, 0u);                 /* 0A6A28 */
        a1 -= 2u; wr16(m, a1, 0u);                 /* 0A6A2C */
        a1 -= 4u; wr32(m, a1, 0x00034172u);        /* 0A6A30 move.l #$34172 */
        wr16(m, a5 + 0x1CF0u,                      /* 0A6A36 subq.w #1 */
             (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
        wr32(m, a5 + 0x1D00u, a1);                 /* 0A6A3A move.l a1 */
    }

    d4 = (uint16_t)(d4 - 0x10u);                   /* 0A6A3E subi.w #$10,d4 */
    d5 = (uint16_t)(d5 - 0x10u);                   /* 0A6A42 subi.w #$10,d5 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;

    if (rd16(m, a5 + 0x1CF0u) != 0) {              /* 0A6A46 tst.w / beq */
        a1 = rd32(m, a5 + 0x1D00u);                /* 0A6A4C movea.l */
        a1 -= 2u; wr16(m, a1, 1u);                 /* 0A6A50 */
        a1 -= 2u; wr16(m, a1, 1u);                 /* 0A6A54 */
        a1 -= 2u; wr16(m, a1, 2u);                 /* 0A6A58 */
        a1 -= 2u; wr16(m, a1, d5);                 /* 0A6A5C */
        a1 -= 2u; wr16(m, a1, d4);                 /* 0A6A5E */
        a1 -= 2u; wr16(m, a1, 0u);                 /* 0A6A60 */
        a1 -= 2u; wr16(m, a1, 0u);                 /* 0A6A64 */
        a1 -= 4u; wr32(m, a1, 0x00034172u);        /* 0A6A68 move.l #$34172 */
        wr16(m, a5 + 0x1CF0u,                      /* 0A6A6E subq.w #1 */
             (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
        wr32(m, a5 + 0x1D00u, a1);                 /* 0A6A72 move.l a1 */
    }

    r->d[0] = rd32(m, sp - 4u);                    /* 0A6A76 movem.l (a7)+ */
    r->d[1] = rd32(m, sp - 8u);
    r->a[1] = a1;                                  /* A1 is scratch, left as written */
    r->a[7] = sp + 4u;                             /* rts */
    return 0;
}
