/* ROM 0x000B56: deactivate every task slot in 0x408162..0x40E162 matching
 * the 16-bit task ID on the stack, then yield if the current slot's header
 * word is non-negative. */
#include "kk_auto.h"

int Kk_000B56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t id = rd16(m, sp + 4u);                /* 0x000B5A move.w $c(a7),d0 */
    uint32_t a6;

    r->a[7] = sp - 8u;                             /* 0x000B56 movem.l d0/a6,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    for (a6 = 0x00408162u; a6 < 0x0040E162u; a6 += 0x200u) { /* 0x000B5E..0x000B7A */
        if (rd16(m, a6) != 0u && rd16(m, a6 + 6u) == id)     /* 0x000B64..0x000B6C */
            wr16(m, a6, 0u);                                 /* 0x000B6E */
    }

    a6 = rd32(m, 0x0040E162u);                     /* 0x000B7C */
    if ((int16_t)rd16(m, a6 - 2u) >= 0) {          /* 0x000B82..0x000B8A */
        r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x000B86 movem.l (a7)+ */
        r->a[6] = rd32(m, r->a[7] + 4u);
        r->a[7] = sp;
        wr16(m, r->a[7] + 4u, 1u);                 /* 0x000B8E move.w #1,$4(a7) */
        if (r->pc != 0x000B56u) return -1;         /* old callers that do not look at r->pc after the call: stop there */
        r->pc = 0x000A86u;                         /* 0x000B94 bra.w $a86: the task removed itself, it never comes back */
        return 0;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x000B86 movem.l (a7)+ */
    r->a[6] = rd32(m, r->a[7] + 4u);
    if (r->pc == 0x000B56u) r->pc = rd32(m, sp);   /* 0x000B8C rts; a pc left at 0x000B56 would pass a later old-style call for a new one */
    r->a[7] = sp + 4u;
    return 0;
}
