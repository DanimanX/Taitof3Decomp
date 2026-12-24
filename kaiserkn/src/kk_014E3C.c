/* ROM 0x014E3C: dash 0x014CFA on contact: spark and effect task 0x23 */
#include "kk_auto.h"

int Kk_014E3C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    r->d[0] = 0x0u;                                                    /* 0x014E3C moveq #$0, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 0x04u));                  /* 0x014E3E move.w $4(a2), d1 */
    push_long(m, r, 0x014E48u);                                        /* 0x014E42 jsr $4d7d6.l */
    if (Kk_04D7D6(m, r) < 0) return -1;
    push_long(m, r, a2);                                               /* 0x014E48 move.l a2, -(a7) */
    push_word(m, r, 0x0023u);                                          /* 0x014E4A move.w #$23, -(a7) */
    push_long(m, r, 0x014E52u);                                        /* 0x014E4E jsr $c3e.w */
    if (Kk_000C3E(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x014E52 addq.l #$6, a7 */
    r->pc = 0x014E54u; return 0;
}
