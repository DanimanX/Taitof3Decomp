/* ROM 0x0180BC: set the two high bits of byte +0x2A in all 24 bubble slots.
 * Fixed (Codewhale, stack check): added the missing movem.l prologue save below SP (and the matching rts/stack accounting).
 */

#include "bb_auto.h"

static int s_0180BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t bubble = r->a[5] - 0x66B8u;       /* 0x0180C0 */
    /* 0x0180BC/0x0180D8 save and restore D0-D1/A0. */
    for (unsigned i = 0; i < 24; ++i, bubble += 0x40u) { /* 0x0180C4-0x0180D4 */
        wr8(m, bubble + 0x2Au, rd8(m, bubble + 0x2Au) | 0xC0u); /* 0x0180CA */
    }
    r->a[7] += 4u;                             /* 0x0180DC */
    return 0;
}

/* prologue/epilogue restore: the ROM saves d0-d1/a0 at entry (movem.l d0-d1/a0,-(a7))
 * and pops it before the rts; the body is s_0180BC (unchanged translation). */
int Bb_0180BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    int rc;

    r->a[7] = sp0 - 0xCu;                    /* movem.l d0-d1/a0,-(a7) */
    wr32(m, r->a[7] + 0x00u, r->d[0]);
    wr32(m, r->a[7] + 0x04u, r->d[1]);
    wr32(m, r->a[7] + 0x08u, r->a[0]);
    rc = s_0180BC(m, r);
    r->a[7] = sp0 + 4u;                     /* movem.l (a7)+ ; rts */
    return rc;
}
