/* ROM 0x030F7C: fighter task entry: pops object pointer A2 from stack, runs 0x02A522 initialization,
 * stores handler/callback pointers and stack pointer in A2, clears +0x138/+0x13B, and calls 0x02A596. */
#include "kk_auto.h"

int Kk_030F7C(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc != 0x030F7Cu) return -1;

    r->a[2] = rd32(m, r->a[7]);                                      /* 0x030F7C movea.l (a7)+,a2 */
    r->a[7] += 4u;
    push_long(m, r, 0x00030F84u);                                    /* 0x030F7E jsr $2a522.l */
    if (Kk_02A522(m, r) < 0) return -1;
    wr32(m, r->a[2] + 0x104u, 0x00031056u);                          /* 0x030F84 move.l #$31056,$104(a2) */
    wr32(m, r->a[2] + 0x108u, 0x00031276u);                          /* 0x030F8C move.l #$31276,$108(a2) */
    wr32(m, r->a[2] + 0x10Cu, 0x00031276u);                          /* 0x030F94 move.l #$31276,$10c(a2) */
    wr32(m, r->a[2] + 0x100u, 0x0003107Au);                          /* 0x030F9C move.l #$3107a,$100(a2) */
    wr16(m, r->a[2] + 0x126u, 0xAFFFu);                              /* 0x030FA4 move.w #$afff,$126(a2) */
    wr32(m, r->a[2] + 0x122u, r->a[7]);                              /* 0x030FAA move.l a7,$122(a2) */
    wr8(m, r->a[2] + 0x138u, 0u);                                    /* 0x030FAE clr.b $138(a2) */
    wr16(m, r->a[2] + 0x13Bu, 0u);                                   /* 0x030FB2 clr.w $13b(a2) */
    push_long(m, r, 0x00030FBCu);                                    /* 0x030FB6 jsr $2a596.l */
    r->pc = 0x0002A596u;
    return 0;
}
