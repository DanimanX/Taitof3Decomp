/* ROM 0x0C5796: clear the stage's 22 player/enemy bookkeeping words around A5
 * (the two 0x14C/0x14E, 0x8E4/0x8F2 and 0x8C2 globals, the player slots at
 * A5+0xDC/A5-0x800, the free-list heads and the +0x16 mode word). No branch,
 * no callee: every store below leaves all registers untouched. */
#include "ea_auto.h"

int Ea_0C5796(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x0008u, 0u);                     /* 0x0C5796 clr.w $8(a5) */
    wr16(m, a5 + 0x08E4u, 0u);                     /* 0x0C579A clr.w $8e4(a5) */
    wr16(m, a5 - 0x0790u, 0u);                     /* 0x0C579E clr.w -$790(a5) */
    wr16(m, a5 + 0x014Cu, 0u);                     /* 0x0C57A2 clr.w $14c(a5) */
    wr16(m, a5 - 0x078Eu, 0u);                     /* 0x0C57A6 clr.w -$78e(a5) */
    wr16(m, a5 + 0x014Eu, 0u);                     /* 0x0C57AA clr.w $14e(a5) */
    wr32(m, a5 - 0x07E0u, 0u);                     /* 0x0C57AE clr.l -$7e0(a5) */
    wr32(m, a5 + 0x00FCu, 0u);                     /* 0x0C57B2 clr.l $fc(a5) */
    wr32(m, a5 - 0x0800u, 0u);                     /* 0x0C57B6 clr.l -$800(a5) */
    wr32(m, a5 + 0x00DCu, 0u);                     /* 0x0C57BA clr.l $dc(a5) */
    wr32(m, a5 - 0x0804u, 0u);                     /* 0x0C57BE clr.l -$804(a5) */
    wr32(m, a5 + 0x00D8u, 0u);                     /* 0x0C57C2 clr.l $d8(a5) */
    wr16(m, a5 - 0x07FCu, 0u);                     /* 0x0C57C6 clr.w -$7fc(a5) */
    wr16(m, a5 + 0x00E0u, 0u);                     /* 0x0C57CA clr.w $e0(a5) */
    wr16(m, a5 - 0x0788u, 0u);                     /* 0x0C57CE clr.w -$788(a5) */
    wr16(m, a5 + 0x0154u, 0u);                     /* 0x0C57D2 clr.w $154(a5) */
    wr16(m, a5 + 0x0016u, 0u);                     /* 0x0C57D6 clr.w $16(a5) */
    wr16(m, a5 + 0x08F2u, 0u);                     /* 0x0C57DA clr.w $8f2(a5) */
    wr32(m, a5 - 0x07E8u, 0u);                     /* 0x0C57DE clr.l -$7e8(a5) */
    wr32(m, a5 + 0x00F4u, 0u);                     /* 0x0C57E2 clr.l $f4(a5) */
    wr16(m, a5 - 0x001Au, 0u);                     /* 0x0C57E6 clr.w -$1a(a5) */
    wr16(m, a5 + 0x08C2u, 0u);                     /* 0x0C57EA clr.w $8c2(a5) */
    r->a[7] += 4u;                                 /* 0x0C57EE rts */
    return 0;
}
