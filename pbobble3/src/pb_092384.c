/* ROM 0x092384: advance object (A4) state (Y += 0x20000, VX <<= 3, Z = 0, scale = 0x100) and set (A6) = 0x0923A2. */
#include "pb_auto.h"

int Pb_092384(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint32_t d0 = rd32(m, a4 + 0u);                  /* 0x092384 movem.l (a4), d0-d2 */
    uint32_t d1 = rd32(m, a4 + 4u);
    uint32_t d2 = rd32(m, a4 + 8u);
    uint32_t d3;
    uint32_t d4;

    d1 += 0x00020000u;                              /* 0x092388 addi.l #$20000, d1 */
    d2 <<= 3;                                       /* 0x09238E asl.l #$3, d2 */
    d3 = 0u;                                        /* 0x092390 moveq #$0, d3 */
    d4 = set_word(r->d[4], 0x0100u);                /* 0x092392 move.w #$100, d4 */

    wr32(m, a4 + 0u, d0);                           /* 0x092396 movem.l d0-d5, (a4) */
    wr32(m, a4 + 4u, d1);
    wr32(m, a4 + 8u, d2);
    wr32(m, a4 + 12u, d3);
    wr32(m, a4 + 16u, d4);
    wr32(m, a4 + 20u, r->d[5]);
    wr32(m, a6, 0x000923A2u);                       /* 0x09239A move.l #$923a2, (a6) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[7] += 4u;                                  /* 0x0923A0 rts */
    return 0;
}
