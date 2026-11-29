/* ROM 0x16FE4C: seed the ten 12-byte default high-score records at A5+0x4E3A
 * (0x40CE3A) from the ten 10-byte ROM templates at 0x16FE84 and clear the two
 * 16-bit counters just below the table (A5+0x4E30, A5+0x4E38). Each template
 * is score.l, name.l (4 chars), word; each destination slot is score.l,
 * word, 0xFFFF, name.l. Called once from the ranking-screen init at 0x01044C.
 *
 *   16FE4C  movem.l {D0 A0 A1},-(SP)
 *   16FE50  A0 = A5+0x4E3A ; A1 = 0x16FE84 ; D0.w = 9
 *   16FE5E  (A0) = (A1)+ ; 8(A0) = (A1)+ ; 4(A0) = (A1)+ ; 6(A0) = 0xFFFF
 *   16FE6E  A0 += 12 ; dbra D0,0x16FE5E        (ten records)
 *   16FE76  A5+0x4E30 = 0 ; A5+0x4E38 = 0
 *   16FE7E  movem.l (SP)+ ; rts
 *
 * Every register is restored, only the table and the two counters change. */
#include "ea_auto.h"

int Ea_16FE4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x4E3Au;                        /* 0x16FE50 lea $4e3a(a5),a0 */
    uint32_t a1 = 0x0016FE84u;                         /* 0x16FE54 lea $16fe84(pc),a1 */
    uint16_t d0 = 9u;                                  /* 0x16FE5A move.w #$9,d0 */

    r->a[7] = sp - 12u;                                /* 0x16FE4C movem.l */
    wr32(m, sp - 4u, r->a[1]);
    wr32(m, sp - 8u, r->a[0]);
    wr32(m, sp - 12u, r->d[0]);

    for (;;) {
        wr32(m, a0, rd32(m, a1));                      /* 0x16FE5E move.l (a1)+,(a0) */
        a1 += 4u;
        wr32(m, a0 + 8u, rd32(m, a1));                 /* 0x16FE60 move.l (a1)+,$8(a0) */
        a1 += 4u;
        wr16(m, a0 + 4u, rd16(m, a1));                 /* 0x16FE64 move.w (a1)+,$4(a0) */
        a1 += 2u;
        wr16(m, a0 + 6u, 0xFFFFu);                     /* 0x16FE68 */
        a0 += 12u;                                     /* 0x16FE6E lea $c(a0),a0 */
        d0 = (uint16_t)(d0 - 1u);                      /* 0x16FE72 dbra d0 */
        if (d0 == 0xFFFFu)
            break;
    }

    wr16(m, a5 + 0x4E30u, 0u);                         /* 0x16FE76 clr.w */
    wr16(m, a5 + 0x4E38u, 0u);                         /* 0x16FE7A clr.w */

    r->d[0] = rd32(m, sp - 12u);                       /* 0x16FE7E movem.l (SP)+ */
    r->a[0] = rd32(m, sp - 8u);
    r->a[1] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                                 /* 0x16FE82 rts */
    return 0;
}
