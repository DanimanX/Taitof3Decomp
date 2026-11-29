/* ROM 0x15923C: append one 0x10-byte record of A3 to the object A1/A2 —
 * copy its two words into A1+0xA/+0xC, advance A3 past the record, publish
 * the new A3 at A2+0x5A2, grow the A2+0x5AA total by 0x24 and bump the
 * A2+0x5AE count.
 *
 *   15923C  w[A1+0xA] = w[A3+6]
 *   159242  w[A1+0xC] = w[A3+8]
 *   159248  A3 += 0x10
 *   15924C  l[A2+0x5A2] = A3
 *   159250  l[A2+0x5AA] += 0x24
 *   159258  w[A2+0x5AE] += 1
 *   15925C  rts
 *
 * Only A3, the words at A1+0xA/+0xC and the A2 block change; D0-D7/A0-D2/
 * A4-A6 are untouched. */
#include "ea_auto.h"

int Ea_15923C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1], a2 = r->a[2], a3 = r->a[3];

    wr16(m, a1 + 0x0Au, rd16(m, a3 + 0x06u));        /* 0x15923C */
    wr16(m, a1 + 0x0Cu, rd16(m, a3 + 0x08u));        /* 0x159242 */
    a3 += 0x10u;                                     /* 0x159248 lea $10(a3),a3 */
    r->a[3] = a3;
    wr32(m, a2 + 0x05A2u, a3);                       /* 0x15924C move.l a3,$5a2(a2) */
    wr32(m, a2 + 0x05AAu,                            /* 0x159250 addi.l #$24,$5aa(a2) */
         rd32(m, a2 + 0x05AAu) + 0x24u);
    wr16(m, a2 + 0x05AEu,                            /* 0x159258 addq.w #1,$5ae(a2) */
         (uint16_t)(rd16(m, a2 + 0x05AEu) + 1u));
    r->a[7] += 4u;                                   /* 0x15925C rts */
    return 0;
}
