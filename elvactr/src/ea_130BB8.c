/* ROM 0x130BB8: manage cyclic index at A5+0x34E6 and reset counter at A5+0x34E4,
 * copying a 10-long table to 0x441084 when triggered. */
#include "ea_auto.h"

int Ea_130BB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint16_t v;

    r->a[7] = sp - 12;                            /* 0x130BB8 movem.l */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, a0);
    wr32(m, r->a[7] + 8u, a1);

    v = rd16(m, a5 + 0x34E4u);                    /* 0x130BBC subq.w */
    v--;
    wr16(m, a5 + 0x34E4u, v);

    if ((int16_t)v > 0) goto skip_block;           /* 0x130BC0 bgt.w */

    wr16(m, a5 + 0x34E4u, 2);                     /* 0x130BC4 move.w #$2 */

    d0 = (d0 & 0xFFFF0000u) | rd16(m, a5 + 0x34E6u); /* 0x130BCA move.w */

    a0 = 0x130BFEu + (d0 & 0xFFFFu) * 4;          /* 0x130BCE lea.l */
    a1 = 0x441084u;                               /* 0x130BD6 lea.l */

    d0 = 9;                                       /* 0x130BDC moveq #$9 */
    do {                                          /* 0x130BDE..130BE0 dbra */
        wr32(m, a1, rd32(m, a0));
        a0 += 4;
        a1 += 4;
    } while (d0-- > 0);

    v = rd16(m, a5 + 0x34E6u);                    /* 0x130BE4 addq.w */
    v++;
    wr16(m, a5 + 0x34E6u, v);

    if ((uint16_t)v <= 9) goto skip_block;         /* 0x130BE8..130BEE cmpi.w/bls.w */

    wr16(m, a5 + 0x34E6u, 0);                     /* 0x130BF2 move.w #$0 */

skip_block:
    d0 = rd32(m, sp - 12);                        /* 0x130BF8 movem.l */
    a0 = rd32(m, sp - 8);
    a1 = rd32(m, sp - 4);
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4;                             /* 0x130BFC rts */
    return 0;
}
