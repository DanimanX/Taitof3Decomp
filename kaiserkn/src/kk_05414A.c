/* ROM 0x05414A: clear skip/confirm word A5-0x1E96, check A2/A3 inputs via 0x054220, restore A0/A1, and fall through to 0x05415E. */
#include "kk_auto.h"

int Kk_05414A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 - 0x1E96u, 0u);                                     /* 0x05414A clr.w -$1e96(a5) */
    push_long(m, r, r->a[1]);                                      /* 0x05414E movem.l a0-a1, -(a7) */
    push_long(m, r, r->a[0]);
    r->a[1] = r->a[3];                                             /* 0x054152 movea.l a3, a1 */
    r->a[0] = r->a[2];                                             /* 0x054154 movea.l a2, a0 */
    push_long(m, r, 0x0005415Au);                                  /* 0x054156 jsr $54220(pc) */
    if (Kk_054220(m, r) < 0)
        return -1;
    r->a[0] = rd32(m, r->a[7]);                                    /* 0x05415A movem.l (a7)+, a0-a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    return Kk_05415E(m, r);                                        /* 0x05415E fall through */
}
