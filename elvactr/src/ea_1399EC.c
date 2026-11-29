/* ROM 0x1399EC: save registers, call 0x16F018, restore registers, clear A4+0x2A, call 0x139A26, return */
#include "ea_auto.h"

int Ea_1399EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2], a3 = r->a[3], a4 = r->a[4];

    r->a[7] = sp - 52u;                            /* 0x1399EC movem.l d0-d7/a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, d3);
    wr32(m, r->a[7] + 16u, d4);
    wr32(m, r->a[7] + 20u, d5);
    wr32(m, r->a[7] + 24u, d6);
    wr32(m, r->a[7] + 28u, d7);
    wr32(m, r->a[7] + 32u, a0);
    wr32(m, r->a[7] + 36u, a1);
    wr32(m, r->a[7] + 40u, a2);
    wr32(m, r->a[7] + 44u, a3);
    wr32(m, r->a[7] + 48u, a4);

    push_long(m, r, 0x1399F6u);                    /* 0x1399F0 jsr $16f018.l */
    Ea_16F018(m, r);

    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x1399F6 movem.l (a7)+, d0-d7/a0-a4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->d[6] = rd32(m, r->a[7] + 24u);
    r->d[7] = rd32(m, r->a[7] + 28u);
    r->a[0] = rd32(m, r->a[7] + 32u);
    r->a[1] = rd32(m, r->a[7] + 36u);
    r->a[2] = rd32(m, r->a[7] + 40u);
    r->a[3] = rd32(m, r->a[7] + 44u);
    r->a[4] = rd32(m, r->a[7] + 48u);
    r->a[7] = sp;                                  /* restored SP */

    wr32(m, r->a[4] + 0x2Au, 0u);                  /* 0x1399FA move.l #$0, $2a(a4) */

    push_long(m, r, 0x139A06u);                    /* 0x139A02 bsr.w $139a26 */
    Ea_139A26(m, r);

    r->a[7] = sp + 4u;                             /* 0x139A06 rts pops return address */
    return 0;
}
