/* ROM 0x0019AC: Bus Error exception handler — save D0-D7/A0-A7 and SP, unpack frame via Pb_0019CC, print fault details via Pb_0019F4 and Pb_001BFA, mask interrupts, and halt at 0x0019C6. */
#include "pb_auto.h"

int Pb_0019AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t base = a5 - 0x2500u;
    int i, rc;

    for (i = 0; i < 8; i++) {                       /* 0x0019AC movem.l d0-d7/a0-a7, -$2500(a5) */
        wr32(m, base + (uint32_t)i * 4u, r->d[i]);
    }
    for (i = 0; i < 8; i++) {
        wr32(m, base + 32u + (uint32_t)i * 4u, r->a[i]);
    }
    wr32(m, a5 - 0x24B6u, r->a[7]);                 /* 0x0019B2 move.l a7, -$24b6(a5) */

    push_long(m, r, 0x000019BAu);                   /* 0x0019B6 bsr.w $19cc */
    rc = Pb_0019CC(m, r);
    if (rc < 0) {
        return rc;
    }

    push_long(m, r, 0x000019BEu);                   /* 0x0019BA bsr.w $19f4 */
    rc = Pb_0019F4(m, r);
    if (rc < 0) {
        return rc;
    }

    push_long(m, r, 0x000019C2u);                   /* 0x0019BE bsr.w $1bfa */
    rc = Pb_001BFA(m, r);
    if (rc < 0) {
        return rc;
    }

    r->sr |= 0x0700u;                               /* 0x0019C2 ori.w #$700, sr */
    /* 0x0019C6 jmp $19c6.l: capture stops at halt loop, SP stays at entry_SP. */
    return 0;
}
