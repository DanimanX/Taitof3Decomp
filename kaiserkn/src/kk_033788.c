/* ROM 0x033788: AI handlers 0x033788-0x0337C7 (ptr targets of the jump table 0x001006) */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_033788(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x033790u: goto L_033790;
    case 0x0337C8u: goto L_0337C8;
    default: goto L_033788;
    }

L_033788:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x033788 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    push_long(m, r, 0x033790u);                                        /* 0x03378A jsr $2a522.l */
    return leave(r, 0x02A522u);
L_033790:
    wr32(m, r->a[2] + 0x104u, 0x33872u);                               /* 0x033790 move.l #$33872, $104(a2) */
    wr32(m, r->a[2] + 0x108u, 0x33A3Au);                               /* 0x033798 move.l #$33a3a, $108(a2) */
    wr32(m, r->a[2] + 0x10Cu, 0x33A3Au);                               /* 0x0337A0 move.l #$33a3a, $10c(a2) */
    wr32(m, r->a[2] + 0x100u, 0x33896u);                               /* 0x0337A8 move.l #$33896, $100(a2) */
    wr16(m, r->a[2] + 0x126u, 0xAFFFu);                                /* 0x0337B0 move.w #$afff, $126(a2) */
    wr32(m, r->a[2] + 0x122u, r->a[7]);                                /* 0x0337B6 move.l a7, $122(a2) */
    wr8(m, r->a[2] + 0x138u, 0u);                                      /* 0x0337BA clr.b $138(a2) */
    wr16(m, r->a[2] + 0x13Au, 0u);                                     /* 0x0337BE clr.w $13a(a2) */
    push_long(m, r, 0x0337C8u);                                        /* 0x0337C2 jsr $2a596.l */
    return leave(r, 0x02A596u);
L_0337C8:
    r->a[7] = rd32(m, r->a[2] + 0x122u);                               /* 0x0337C8 movea.l $122(a2), a7 */
    if ((r->d[7] & 0x4000000u) != 0u) return leave(r, 0x0337E0u);      /* 0x0337CC btst.b #$1a, d7; 0x0337D0 bne.b $337e0 */
    if ((r->d[7] & 0x80000000u) != 0u) return leave(r, 0x0337E0u);     /* 0x0337D2 btst.b #$1f, d7; 0x0337D6 bne.b $337e0 */
    if ((r->d[7] & 0x20000000u) != 0u) return leave(r, 0x0337E0u);     /* 0x0337D8 btst.b #$1d, d7; 0x0337DC bne.b $337e0 */
    return leave(r, 0x0337EEu);                                        /* 0x0337DE bra.b $337ee */
}
