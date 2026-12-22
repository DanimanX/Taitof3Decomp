/* ROM 0x03A008: AI handlers 0x03A008-0x03A03D (ptr targets of the jump table 0x001006) */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03A008(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03A010u: goto L_03A010;
    case 0x03A036u: goto L_03A036;
    default: goto L_03A008;
    }

L_03A008:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x03A008 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    push_long(m, r, 0x03A010u);                                        /* 0x03A00A jsr $2a522.l */
    return leave(r, 0x02A522u);
L_03A010:
    wr32(m, r->a[2] + 0x100u, 0x3A7F6u);                               /* 0x03A010 move.l #$3a7f6, $100(a2) */
    wr32(m, r->a[2] + 0x104u, 0x3A7AAu);                               /* 0x03A018 move.l #$3a7aa, $104(a2) */
    wr32(m, r->a[2] + 0x108u, 0x3A6D2u);                               /* 0x03A020 move.l #$3a6d2, $108(a2) */
    wr32(m, r->a[2] + 0x10Cu, 0x3A6D2u);                               /* 0x03A028 move.l #$3a6d2, $10c(a2) */
    push_long(m, r, 0x03A036u);                                        /* 0x03A030 jsr $2a596.l */
    return leave(r, 0x02A596u);
L_03A036:
    wr16(m, r->a[2] + 0x11Eu, 0u);                                     /* 0x03A036 clr.w $11e(a2) */
    wr32(m, r->a[2] + 0x120u, r->a[7]);                                /* 0x03A03A move.l a7, $120(a2) */
    r->a[7] = rd32(m, r->a[2] + 0x120u);                               /* 0x03A03E movea.l $120(a2), a7 */
    wr32(m, r->a[2] + 0x100u, 0x3A7F6u);                               /* 0x03A042 move.l #$3a7f6, $100(a2) */
    return leave(r, 0x03A052u);                                        /* 0x03A04A bra.b $3a052 */
}
